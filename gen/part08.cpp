// Generated. Do not edit.
#include "types_impl.h"
#ifdef __3DS__
#include <atomic>
// 3DS: the GBS emulator runs on a native thread (see GbsPlayer.cs in part05.cpp).
// That thread must never allocate managed memory and must not depend on the
// main thread's frame rate, so the PCM it produces goes straight into the
// platform stream the mixer thread reads (plat::streamSubmit is thread-safe and
// native). The managed queue of CDynamicEffectInstance is bypassed; that class
// still applies play/pause/stop/volume to the same stream from Game1.Update.
namespace gbs3ds {
std::atomic<bool> threaded{false};
::plat::Stream* stream(::GBSPlayer::Sound* sound) {
    auto* out = sound->_soundOutput;
    return (out && out->_instance) ? out->_instance->stream : nullptr;
}
// Chunks (10 ms each) waiting in the output stream.
int pending(::GBSPlayer::Sound* sound) { return ::plat::streamPending(stream(sound)); }
}
#endif
// ---- SimpleFps.cs
auto ::ProjectZ::Base::SimpleFps::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    (this->_now = (gameTime->get_TotalGameTime()).get_TotalSeconds());
    (this->_elapsed = (this->_now - this->_last));
    if ((this->_elapsed > this->MsgFrequency))
    {
        (this->Msg = ::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat({__S(1), ::System::ToStrF((this->_frames / this->_elapsed), __S(2), 7)}), ::System::String::Concat({__S(3), ::System::ToStrF(this->_updates, __S(4), 3)})), ::System::String::Concat({__S(5), ::System::ToStrF(this->_frames, __S(4), 3)})), ::System::String::Concat({__S(6), ::System::ToStrF(this->_elapsed, __S(2), 7)})));
        (this->_frames = 0.0);
        (this->_updates = 0.0);
        (this->_last = this->_now);
    }
    (this->_updates++);
}

auto ::ProjectZ::Base::SimpleFps::CountDraw() -> void {
    (this->_frames++);
}

// ---- Sound.cs
auto ::GBSPlayer::Sound::__ctor() -> ::GBSPlayer::Sound* {
    this->_soundBuffer = ::System::Array<uint8_t>::New(882);
    this->_soundRegister = ::System::Array<uint8_t>::New(48);
    this->_waveOne = 1;
    this->_waveTwo = 1;
    this->_waveNibbles = ::System::Array<uint8_t>::New(32);
    (this->_soundOutput = (::System::gc_alloc<::GBSPlayer::CDynamicEffectInstance>())->__ctor(44100));
    return this;
}

auto ::GBSPlayer::Sound::Init() -> void {
    (this->_frameSeqAcc = 0.0);
    (this->_frameSequencerCounter = ((uint8_t)0));
    (this->_square1LengthCounter = ((uint8_t)0));
    (this->_square2LengthCounter = ((uint8_t)0));
    (this->_waveLengthCounter = ((uint8_t)0));
    (this->_noiseLengthCounter = ((uint8_t)0));
    (this->_modeOneFreqCounter = 0.0);
    (this->_modeTwoFreqCounter = 0.0);
    (this->_modeThreeFreqCounter = 0.0);
    (this->_square1EnvelopeCounter = 0);
    (this->_square2EnvelopeCounter = 0);
    (this->_noiseEnvelopeCounter = 0);
    (this->_highPassFilterCapacitor = 0.0);
    (this->_bufferIndex = 0);
    (this->_bufferCount = 0);
    (this->_endBufferCount = 0);
    (this->WasStopped = false);
}

auto ::GBSPlayer::Sound::IsPlaying() -> bool {
    return (this->_soundOutput->get_State() == static_cast<::Microsoft::Xna::Framework::Audio::SoundState>(0));
}

auto ::GBSPlayer::Sound::FinishedPlaying() -> bool {
    return (this->get_BufferedCount() == 0);
}

auto ::GBSPlayer::Sound::SetStopTime(float length) -> void {
    (this->_endBufferCount = static_cast<int32_t>((length * 44100.0f)));
}

auto ::GBSPlayer::Sound::Pump() -> void {
    this->_soundOutput->Pump(6, 12);
}

auto ::GBSPlayer::Sound::Play() -> void {
    this->_soundOutput->Play();
}

auto ::GBSPlayer::Sound::Pause() -> void {
    this->_soundOutput->Pause();
}

auto ::GBSPlayer::Sound::Resume() -> void {
    this->_soundOutput->Resume();
}

auto ::GBSPlayer::Sound::Stop() -> void {
    (this->WasStopped = false);
    (this->_bufferCount = 0);
    (this->_bufferIndex = 0);
#ifdef __3DS__
    if (gbs3ds::threaded.load(std::memory_order_relaxed))
    {
        ::plat::streamClear(gbs3ds::stream(this));
    }
#endif
    this->_soundOutput->ClearQueuedPcm();
    this->_soundOutput->Stop();
}

auto ::GBSPlayer::Sound::SetVolume(float volume) -> void {
    this->_soundOutput->SetVolume(volume);
}

auto ::GBSPlayer::Sound::AddCurrentBuffer() -> void {
    if ((this->_bufferIndex <= 0))
    {
        (this->_bufferIndex = 0);
        return;
    }
#ifdef __3DS__
    if (gbs3ds::threaded.load(std::memory_order_relaxed))
    {
        ::plat::streamSubmit(gbs3ds::stream(this), reinterpret_cast<const int16_t*>(this->_soundBuffer->data.data()), (this->_bufferIndex / 2));
        (this->_bufferIndex = 0);
        return;
    }
#endif
    ::System::Array<uint8_t>* copy = ::System::Array<uint8_t>::New(this->_bufferIndex);
    ::System::Buffer::BlockCopy(static_cast<::System::ArrayBase*>(this->_soundBuffer), 0, static_cast<::System::ArrayBase*>(copy), 0, this->_bufferIndex);
    this->_soundOutput->SubmitBuffer(copy, 0, copy->get_Length());
    (this->_bufferIndex = 0);
}

auto ::GBSPlayer::Sound::GetDutyPattern(uint8_t duty) -> uint8_t {
    return ([&]() -> uint8_t {  auto __t1 = duty; {  if ((__t1 == ((uint8_t)0))) return ((uint8_t)1); } {  if ((__t1 == ((uint8_t)1))) return ((uint8_t)129); } {  if ((__t1 == ((uint8_t)2))) return ((uint8_t)135); } {  if ((__t1 == ((uint8_t)3))) return ((uint8_t)126); } {  if (true) return ((uint8_t)1); } return ::System::switch_fail<uint8_t>(); }());
}

auto ::GBSPlayer::Sound::UpdateSquare1FrequencyTime() -> void {
    (this->_modeOneFreqTime = (44100.0 / (4194304.0 / static_cast<double>((4 * (2048 - static_cast<int32_t>(this->_square1Frequency)))))));
}

auto ::GBSPlayer::Sound::UpdateSquare2FrequencyTime() -> void {
    (this->_modeTwoFreqTime = (44100.0 / (4194304.0 / static_cast<double>((4 * (2048 - static_cast<int32_t>(this->_square2Frequency)))))));
}

auto ::GBSPlayer::Sound::UpdateWaveFrequencyTime() -> void {
    (this->_modeThreeFreqTime = (44100.0 / (4194304.0 / static_cast<double>((2 * (2048 - static_cast<int32_t>(this->_modeThreeFrequency)))))));
}

auto ::GBSPlayer::Sound::UpdateBuffer() -> void {
    (this->DebugCounter++);
    (this->_frameSeqAcc += 0.011609977324263039);
    while ((this->_frameSeqAcc >= 1.0))
    {
        (this->_frameSeqAcc -= 1.0);
        if (((static_cast<int32_t>(this->_frameSequencerCounter) % 2) == 0))
        {
            (this->_square1LengthCounter++);
            (this->_square2LengthCounter++);
            (this->_waveLengthCounter++);
            (this->_noiseLengthCounter++);
            if (((static_cast<int32_t>(this->_square1LengthCounter) >= this->_square1LengthLoad) && this->_modeOneCounterEnable))
            {
                (this->_soundOnOff &= 254);
            }
            if (((static_cast<int32_t>(this->_square2LengthCounter) >= this->_modeTwoSoundLength) && this->_modeTwoCounterEnable))
            {
                (this->_soundOnOff &= 253);
            }
            if (((static_cast<int32_t>(this->_waveLengthCounter) >= this->_modeThreeSoundLength) && this->_waveLengthEnable))
            {
                (this->_soundOnOff &= 251);
            }
            if (((static_cast<int32_t>(this->_noiseLengthCounter) >= static_cast<int32_t>(this->_noiseLengthLoad)) && this->_noiseLengthEnable))
            {
                (this->_soundOnOff &= 247);
            }
        }
        if ((static_cast<int32_t>(this->_frameSequencerCounter) == 7))
        {
            if ((static_cast<int32_t>(this->_square1EnvelopePeriod) != 0))
            {
                (this->_square1EnvelopeCounter--);
                if (((this->_square1EnvelopeCounter <= 0) && (((!this->_square1EnvelopeAddMode) && (this->_square1Volume > 0)) || (this->_square1EnvelopeAddMode && (this->_square1Volume < 15)))))
                {
                    (this->_square1EnvelopeCounter = static_cast<int32_t>(this->_square1EnvelopePeriod));
                    (this->_square1Volume += (this->_square1EnvelopeAddMode ? 1 : -1));
                }
            }
            if ((static_cast<int32_t>(this->_square2EnvelopePeriod) != 0))
            {
                (this->_square2EnvelopeCounter--);
                if (((this->_square2EnvelopeCounter <= 0) && (((!this->_square2EnvelopeAddMode) && (this->_square2Volume > 0)) || (this->_square2EnvelopeAddMode && (this->_square2Volume < 15)))))
                {
                    (this->_square2EnvelopeCounter = static_cast<int32_t>(this->_square2EnvelopePeriod));
                    (this->_square2Volume += (this->_square2EnvelopeAddMode ? 1 : -1));
                }
            }
            if ((static_cast<int32_t>(this->_noiseEnvelopePeriod) != 0))
            {
                (this->_noiseEnvelopeCounter--);
                if (((this->_noiseEnvelopeCounter <= 0) && (((!this->_noiseEnvelopeAddMode) && (static_cast<int32_t>(this->_noiseVolume) > 0)) || (this->_noiseEnvelopeAddMode && (static_cast<int32_t>(this->_noiseVolume) < 15)))))
                {
                    (this->_noiseEnvelopeCounter = static_cast<int32_t>(this->_noiseEnvelopePeriod));
                    (this->_noiseVolume += static_cast<int32_t>(static_cast<uint8_t>((this->_noiseEnvelopeAddMode ? 1 : -1))));
                }
            }
        }
        if (((static_cast<int32_t>(this->_frameSequencerCounter) == 2) || (static_cast<int32_t>(this->_frameSequencerCounter) == 6)))
        {
            (this->_modeOneSweepCounter++);
            if ((((static_cast<int32_t>(this->_modeOneSweepTime) != 0) && (static_cast<int32_t>(this->_modeOneNumberOfSweepShifts) != 0)) && (static_cast<int32_t>(this->_modeOneSweepCounter) >= static_cast<int32_t>(this->_modeOneSweepTime))))
            {
                (this->_modeOneSweepCounter = ((uint8_t)0));
                int16_t newFreq = static_cast<int16_t>((static_cast<int32_t>(this->_square1Frequency) + ((this->_modeOneSweepSubtraction ? -1 : 1) * (static_cast<int32_t>(this->_square1Frequency) >> static_cast<int32_t>(this->_modeOneNumberOfSweepShifts)))));
                if (((static_cast<int32_t>(newFreq) & 2047) != static_cast<int32_t>(newFreq)))
                {
                    (this->_soundOnOff &= 254);
                }
                else
                {
                    if ((static_cast<int32_t>(newFreq) > 0))
                    {
                        (this->_square1Frequency = newFreq);
                    }
                }
                (this->_soundRegister->at(3) = static_cast<uint8_t>((static_cast<int32_t>(this->_square1Frequency) & 255)));
                (this->_soundRegister->at(4) = static_cast<uint8_t>(((static_cast<int32_t>(this->_soundRegister->at(4)) & 248) + (static_cast<int32_t>(this->_square1Frequency) >> 8))));
                this->UpdateSquare1FrequencyTime();
            }
        }
        (this->_frameSequencerCounter++);
        if ((static_cast<int32_t>(this->_frameSequencerCounter) >= 8))
        {
            (this->_frameSequencerCounter = ((uint8_t)0));
        }
    }
    int16_t channel0 = ((int16_t)0);
    {
        if (this->_square1Running)
        {
            (this->_modeOneFreqCounter++);
            if ((this->_modeOneFreqCounter >= this->_modeOneFreqTime))
            {
                (this->_modeOneFreqCounter -= this->_modeOneFreqTime);
                (this->_waveOne = ((((static_cast<int32_t>(this->_square1DutyPattern) >> (7 - static_cast<int32_t>(this->_square1WaveCounter))) & 1) != 0) ? 1 : 0));
                (this->_square1WaveCounter = static_cast<uint8_t>(((static_cast<int32_t>(this->_square1WaveCounter) + 1) % 8)));
            }
        }
        (channel0 = static_cast<int16_t>((this->_waveOne * this->_square1Volume)));
        if (((static_cast<int32_t>(this->_soundOnOff) & 1) == 0))
        {
            (channel0 = ((int16_t)0));
        }
    }
    int16_t channel1 = ((int16_t)0);
    {
        if (this->_square2Running)
        {
            (this->_modeTwoFreqCounter++);
            if ((this->_modeTwoFreqCounter >= this->_modeTwoFreqTime))
            {
                (this->_modeTwoFreqCounter -= this->_modeTwoFreqTime);
                (this->_waveTwo = ((((static_cast<int32_t>(this->_square2DutyPattern) >> (7 - static_cast<int32_t>(this->_square2WaveCounter))) & 1) != 0) ? 1 : 0));
                (this->_square2WaveCounter = static_cast<uint8_t>(((static_cast<int32_t>(this->_square2WaveCounter) + 1) % 8)));
            }
        }
        (channel1 = static_cast<int16_t>((this->_waveTwo * this->_square2Volume)));
        if (((static_cast<int32_t>(this->_soundOnOff) & 2) == 0))
        {
            (channel1 = ((int16_t)0));
        }
    }
    double channel2 = 0.0;
    {
        if ((((static_cast<int32_t>(this->_soundOnOff) & 4) != 0) && this->_waveDACpower))
        {
            (this->_modeThreeFreqCounter++);
            if ((this->_modeThreeFreqCounter >= this->_modeThreeFreqTime))
            {
                (this->_modeThreeFreqCounter -= this->_modeThreeFreqTime);
                (this->_waveIndex = ((this->_waveIndex + 1) % 32));
                (this->_waveThree = ([&]() -> int16_t {  auto __t1 = this->_waveVolumeCode; {  if ((__t1 == ((uint8_t)0))) return ((int16_t)0); } {  if ((__t1 == ((uint8_t)1))) return static_cast<int16_t>(this->_waveNibbles->at(this->_waveIndex)); } {  if ((__t1 == ((uint8_t)2))) return static_cast<int16_t>((static_cast<int32_t>(this->_waveNibbles->at(this->_waveIndex)) >> 1)); } {  if ((__t1 == ((uint8_t)3))) return static_cast<int16_t>((static_cast<int32_t>(this->_waveNibbles->at(this->_waveIndex)) >> 2)); } {  if (true) return ((int16_t)0); } return ::System::switch_fail<int16_t>(); }()));
            }
        }
        (channel2 = static_cast<double>(((static_cast<int32_t>(this->_waveVolumeCode) == 0) ? 0 : static_cast<int32_t>(this->_waveThree))));
    }
    double channel3 = 0.0;
    {
        (channel3 = 0.0);
        if (((static_cast<int32_t>(this->_soundOnOff) & 8) != 0))
        {
            (channel3 = static_cast<double>((((~static_cast<int32_t>(this->_noiseLfsr)) & 1) * static_cast<int32_t>(this->_noiseVolume))));
            uint8_t s = this->_noiseClockShift;
            double r = ((static_cast<int32_t>(this->_noiseDivisorCode) == 0) ? 0.5 : static_cast<double>(this->_noiseDivisorCode));
            double divisor = ((262144.0 / r) / ::System::Math::Pow(2.0, static_cast<double>(s)));
            double freq = (4194304.0 / divisor);
            int32_t stepSize = 95;
            (this->_noiseTimeSteps += static_cast<double>(stepSize));
            int32_t stepCount = static_cast<int32_t>((this->_noiseTimeSteps / freq));
            if ((stepCount > 1))
            {
                (channel3 /= static_cast<double>(stepCount));
            }
            while ((this->_noiseTimeSteps >= freq))
            {
                (this->_noiseTimeSteps -= freq);
                int16_t lsb = static_cast<int16_t>(((static_cast<int32_t>(this->_noiseLfsr) & 1) ^ ((static_cast<int32_t>(this->_noiseLfsr) >> 1) & 1)));
                (this->_noiseLfsr >>= 1);
                (this->_noiseLfsr = static_cast<int16_t>(((static_cast<int32_t>(this->_noiseLfsr) & -16385) | (static_cast<int32_t>(lsb) << 14))));
                if (this->_noiseWidthMode)
                {
                    (this->_noiseLfsr = static_cast<int16_t>(((static_cast<int32_t>(this->_noiseLfsr) & -65) | (static_cast<int32_t>(lsb) << 6))));
                }
                if ((this->_noiseTimeSteps > freq))
                {
                    (channel3 += (static_cast<double>((((~static_cast<int32_t>(this->_noiseLfsr)) & 1) * static_cast<int32_t>(this->_noiseVolume))) / static_cast<double>(stepCount)));
                }
            }
        }
    }
    double ch1 = (static_cast<double>(channel0) / 15.0);
    double ch2 = (static_cast<double>(channel1) / 15.0);
    double ch3 = (channel2 / 15.0);
    double ch4 = (channel3 / 15.0);
    double left = 0.0;
    double right = 0.0;
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 16) != 0))
    {
        (left += ch1);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 32) != 0))
    {
        (left += ch2);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 64) != 0))
    {
        (left += ch3);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 128) != 0))
    {
        (left += ch4);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 1) != 0))
    {
        (right += ch1);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 2) != 0))
    {
        (right += ch2);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 4) != 0))
    {
        (right += ch3);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 8) != 0))
    {
        (right += ch4);
    }
    int32_t leftCount = 0;
    int32_t rightCount = 0;
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 16) != 0))
    {
        (leftCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 32) != 0))
    {
        (leftCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 64) != 0))
    {
        (leftCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 128) != 0))
    {
        (leftCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 1) != 0))
    {
        (rightCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 2) != 0))
    {
        (rightCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 4) != 0))
    {
        (rightCount++);
    }
    if (((static_cast<int32_t>(this->_channelLeftRightControl) & 8) != 0))
    {
        (rightCount++);
    }
    if ((leftCount > 0))
    {
        (left /= static_cast<double>(leftCount));
    }
    if ((rightCount > 0))
    {
        (right /= static_cast<double>(rightCount));
    }
    double leftVolume = (static_cast<double>((((static_cast<int32_t>(this->_soundOutputLevel) >> 4) & 7) + 1)) / 8.0);
    double rightVolume = (static_cast<double>(((static_cast<int32_t>(this->_soundOutputLevel) & 7) + 1)) / 8.0);
    (left *= leftVolume);
    (right *= rightVolume);
    double mixerOutput = ((left + right) * 0.5);
    if (((static_cast<int32_t>(this->_soundOnOff) & 128) != 128))
    {
        (mixerOutput = 0.0);
    }
    bool anyDacEnabled = (((static_cast<int32_t>(this->_soundOnOff) & 128) != 0) && (static_cast<int32_t>(this->_channelLeftRightControl) != 0));
    double output = this->HighPass(mixerOutput, anyDacEnabled);
    int16_t byteOutput = static_cast<int16_t>((output * 32767.0));
    (this->_soundBuffer->at((this->_bufferIndex++)) = static_cast<uint8_t>((static_cast<int32_t>(byteOutput) & 255)));
    (this->_soundBuffer->at((this->_bufferIndex++)) = static_cast<uint8_t>((static_cast<int32_t>(byteOutput) >> 8)));
    if (((this->_bufferIndex % 2) != 0))
    {
        (this->_bufferIndex = 0);
    }
    (this->_bufferCount++);
    if (((this->_endBufferCount > 0) && (this->_bufferCount > this->_endBufferCount)))
    {
        (this->WasStopped = true);
    }
    if (((this->_bufferIndex >= this->_soundBuffer->get_Length()) || (this->WasStopped && (this->_bufferIndex > 0))))
    {
        this->AddCurrentBuffer();
    }
}

auto ::GBSPlayer::Sound::HighPass(double input, bool dacsEnabled) -> double {
    if ((!dacsEnabled))
    {
        return 0.0;
    }
    double output = (input - this->_highPassFilterCapacitor);
    (this->_highPassFilterCapacitor = (input - (output * 0.99601330891)));
    return output;
}

auto ::GBSPlayer::Sound::get_PendingCount() -> int32_t {
    return this->_soundOutput->GetPendingBufferCount();
}

auto ::GBSPlayer::Sound::get_BufferedCount() -> int32_t {
#ifdef __3DS__
    if (gbs3ds::threaded.load(std::memory_order_relaxed))
    {
        return static_cast<int32_t>(gbs3ds::pending(this));
    }
#endif
    return this->_soundOutput->GetBufferedChunkCount();
}

auto ::GBSPlayer::Sound::get_OutputState() -> ::Microsoft::Xna::Framework::Audio::SoundState {
    return this->_soundOutput->get_State();
}

auto ::GBSPlayer::Sound::get_Item(int32_t index_) -> uint8_t {
    if ((index_ == 65296))
    {
        return this->_soundRegister->at((index_ - 65296));
    }
    if ((index_ == 65297))
    {
        return static_cast<uint8_t>((static_cast<int32_t>(this->_soundRegister->at((index_ - 65296))) & 192));
    }
    if ((index_ == 65298))
    {
        return this->_soundRegister->at((index_ - 65296));
    }
    if ((index_ == 65299))
    {
        return ((uint8_t)0);
    }
    if ((index_ == 65300))
    {
        return this->_soundRegister->at((index_ - 65296));
    }
    if ((index_ == 65301))
    {
        return ((uint8_t)0);
    }
    if ((index_ == 65302))
    {
        return static_cast<uint8_t>((static_cast<int32_t>(this->_soundRegister->at((index_ - 65296))) & 192));
    }
    if ((index_ == 65303))
    {
        return this->_soundRegister->at((index_ - 65296));
    }
    if ((index_ == 65304))
    {
        return ((uint8_t)0);
    }
    if ((index_ == 65305))
    {
        return this->_soundRegister->at((index_ - 65296));
    }
    if ((index_ == 65306))
    {
        return static_cast<uint8_t>((this->_waveDACpower ? 128 : 0));
    }
    if ((index_ == 65307))
    {
        return ((uint8_t)0);
    }
    if ((index_ == 65308))
    {
        return static_cast<uint8_t>((static_cast<int32_t>(this->_waveVolumeCode) << 5));
    }
    if ((index_ == 65309))
    {
        return ((uint8_t)0);
    }
    if ((index_ == 65310))
    {
        return static_cast<uint8_t>((this->_waveLengthEnable ? 64 : 0));
    }
    if (((65311 <= index_) && (index_ <= 65315)))
    {
    }
    if ((index_ == 65316))
    {
        return this->_soundOutputLevel;
    }
    if ((index_ == 65317))
    {
        return this->_channelLeftRightControl;
    }
    if ((index_ == 65318))
    {
        return this->_soundOnOff;
    }
    return this->_soundRegister->at((index_ - 65296));
}

void ::GBSPlayer::Sound::set_Item(int32_t index_, uint8_t value) {
    if ((index_ == 65296))
    {
        (this->_soundRegister->at((index_ - 65296)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 127)));
        (this->_modeOneNumberOfSweepShifts = static_cast<uint8_t>((static_cast<int32_t>(value) & 7)));
        (this->_modeOneSweepSubtraction = ((static_cast<int32_t>(value) & 8) == 8));
        (this->_modeOneSweepTime = static_cast<uint8_t>(((static_cast<int32_t>(value) & 112) >> 4)));
        (this->_modeOneSweepCounter = ((uint8_t)0));
    }
    else
    {
        if ((index_ == 65297))
        {
            (this->_soundRegister->at((index_ - 65296)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 199)));
            (this->_square1LengthLoad = (64 - static_cast<int32_t>(static_cast<uint8_t>((static_cast<int32_t>(value) & 63)))));
            uint8_t waveDuty = static_cast<uint8_t>((static_cast<int32_t>(value) >> 6));
            (this->_square1DutyPattern = ::GBSPlayer::Sound::GetDutyPattern(waveDuty));
        }
        else
        {
            if ((index_ == 65298))
            {
                (this->_soundRegister->at((index_ - 65296)) = value);
                (this->_square1StartVolume = static_cast<uint8_t>((static_cast<int32_t>(value) >> 4)));
                (this->_square1EnvelopeAddMode = ((static_cast<int32_t>(value) & 8) == 8));
                (this->_square1EnvelopePeriod = static_cast<uint8_t>((static_cast<int32_t>(value) & 7)));
            }
            else
            {
                if ((index_ == 65299))
                {
                    (this->_soundRegister->at((index_ - 65296)) = value);
                    (this->_square1Frequency = static_cast<int16_t>(((static_cast<int32_t>(this->_square1Frequency) & 1792) + static_cast<int32_t>(value))));
                    this->UpdateSquare1FrequencyTime();
                }
                else
                {
                    if ((index_ == 65300))
                    {
                        (this->_soundRegister->at((index_ - 65296)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 64)));
                        (this->_square1Frequency = static_cast<int16_t>((((static_cast<int32_t>(value) & 7) << 8) | (static_cast<int32_t>(this->_square1Frequency) & 255))));
                        this->UpdateSquare1FrequencyTime();
                        (this->_modeOneCounterEnable = ((static_cast<int32_t>(value) & 64) == 64));
                        if (((static_cast<int32_t>(value) & 128) == 128))
                        {
                            (this->_square1Running = true);
                            (this->_soundOnOff |= 1);
                            (this->_square1LengthCounter = ((uint8_t)0));
                            (this->_modeOneFreqCounter = 0.0);
                            (this->_square1WaveCounter = ((uint8_t)0));
                            (this->_waveOne = ((((static_cast<int32_t>(this->_square1DutyPattern) >> (7 - static_cast<int32_t>(this->_square1WaveCounter))) & 1) != 0) ? 1 : 0));
                            (this->_square1Volume = static_cast<int32_t>(this->_square1StartVolume));
                            (this->_square1EnvelopeCounter = static_cast<int32_t>(this->_square1EnvelopePeriod));
                            (this->_modeOneSweepCounter = ((uint8_t)0));
                        }
                    }
                    else
                    {
                        if ((index_ == 65301))
                        {
                        }
                        else
                        {
                            if ((index_ == 65302))
                            {
                                (this->_soundRegister->at((index_ - 65296)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 199)));
                                (this->_modeTwoSoundLength = (64 - static_cast<int32_t>(static_cast<uint8_t>((static_cast<int32_t>(value) & 63)))));
                                uint8_t waveDuty = static_cast<uint8_t>((static_cast<int32_t>(value) >> 6));
                                (this->_square2DutyPattern = ::GBSPlayer::Sound::GetDutyPattern(waveDuty));
                            }
                            else
                            {
                                if ((index_ == 65303))
                                {
                                    (this->_soundRegister->at((index_ - 65296)) = value);
                                    (this->_square2StartVolume = static_cast<uint8_t>((static_cast<int32_t>(value) >> 4)));
                                    (this->_square2EnvelopeAddMode = ((static_cast<int32_t>(value) & 8) == 8));
                                    (this->_square2EnvelopePeriod = static_cast<uint8_t>((static_cast<int32_t>(value) & 7)));
                                }
                                else
                                {
                                    if ((index_ == 65304))
                                    {
                                        (this->_soundRegister->at((index_ - 65296)) = value);
                                        (this->_square2Frequency = static_cast<int16_t>(((static_cast<int32_t>(this->_square2Frequency) & 1792) + static_cast<int32_t>(value))));
                                        this->UpdateSquare2FrequencyTime();
                                    }
                                    else
                                    {
                                        if ((index_ == 65305))
                                        {
                                            (this->_soundRegister->at((index_ - 65296)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 64)));
                                            (this->_square2Frequency = static_cast<int16_t>((((static_cast<int32_t>(value) & 7) << 8) + (static_cast<int32_t>(this->_square2Frequency) & 255))));
                                            this->UpdateSquare2FrequencyTime();
                                            (this->_modeTwoCounterEnable = ((static_cast<int32_t>(value) & 64) == 64));
                                            if (((static_cast<int32_t>(value) & 128) == 128))
                                            {
                                                (this->_square2Running = true);
                                                (this->_soundOnOff |= 2);
                                                (this->_square2LengthCounter = ((uint8_t)0));
                                                (this->_modeTwoFreqCounter = 0.0);
                                                (this->_square2WaveCounter = ((uint8_t)0));
                                                (this->_waveTwo = ((((static_cast<int32_t>(this->_square2DutyPattern) >> (7 - static_cast<int32_t>(this->_square2WaveCounter))) & 1) != 0) ? 1 : 0));
                                                (this->_square2Volume = static_cast<int32_t>(this->_square2StartVolume));
                                                (this->_square2EnvelopeCounter = static_cast<int32_t>(this->_square2EnvelopePeriod));
                                            }
                                        }
                                        else
                                        {
                                            if ((index_ == 65306))
                                            {
                                                (this->_waveDACpower = ((static_cast<int32_t>(value) & 128) == 128));
                                            }
                                            else
                                            {
                                                if ((index_ == 65307))
                                                {
                                                    (this->_modeThreeSoundLength = (256 - static_cast<int32_t>(value)));
                                                }
                                                else
                                                {
                                                    if ((index_ == 65308))
                                                    {
                                                        (this->_waveVolumeCode = static_cast<uint8_t>(((static_cast<int32_t>(value) >> 5) & 3)));
                                                        (this->_waveThree = ([&]() -> int16_t {  auto __t1 = this->_waveVolumeCode; {  if ((__t1 == ((uint8_t)1))) return static_cast<int16_t>(this->_waveNibbles->at(this->_waveIndex)); } {  if ((__t1 == ((uint8_t)2))) return static_cast<int16_t>((static_cast<int32_t>(this->_waveNibbles->at(this->_waveIndex)) >> 1)); } {  if ((__t1 == ((uint8_t)3))) return static_cast<int16_t>((static_cast<int32_t>(this->_waveNibbles->at(this->_waveIndex)) >> 2)); } {  if (true) return ((int16_t)0); } return ::System::switch_fail<int16_t>(); }()));
                                                    }
                                                    else
                                                    {
                                                        if ((index_ == 65309))
                                                        {
                                                            (this->_modeThreeFrequency = static_cast<int16_t>(((static_cast<int32_t>(this->_modeThreeFrequency) & 1792) + static_cast<int32_t>(value))));
                                                            this->UpdateWaveFrequencyTime();
                                                        }
                                                        else
                                                        {
                                                            if ((index_ == 65310))
                                                            {
                                                                (this->_modeThreeFrequency = static_cast<int16_t>(((static_cast<int32_t>(this->_modeThreeFrequency) & 255) + ((static_cast<int32_t>(value) & 7) << 8))));
                                                                this->UpdateWaveFrequencyTime();
                                                                bool trigger = ((static_cast<int32_t>(value) & 128) == 128);
                                                                (this->_waveLengthEnable = ((static_cast<int32_t>(value) & 64) == 64));
                                                                if ((this->_waveDACpower && trigger))
                                                                {
                                                                    (this->_soundOnOff |= 4);
                                                                    (this->_waveLengthCounter = ((uint8_t)0));
                                                                    (this->_modeThreeFreqCounter = 0.0);
                                                                    (this->_waveIndex = 31);
                                                                    (this->_waveThree = ((int16_t)0));
                                                                }
                                                            }
                                                            else
                                                            {
                                                                if ((index_ == 65311))
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    if ((index_ == 65312))
                                                                    {
                                                                        (this->_noiseLengthLoad = static_cast<uint8_t>((64 - (static_cast<int32_t>(value) & 63))));
                                                                    }
                                                                    else
                                                                    {
                                                                        if ((index_ == 65313))
                                                                        {
                                                                            (this->_noiseInitVolume = static_cast<uint8_t>((static_cast<int32_t>(value) >> 4)));
                                                                            (this->_noiseEnvelopeAddMode = ((static_cast<int32_t>(value) & 8) == 8));
                                                                            (this->_noiseEnvelopePeriod = static_cast<uint8_t>((static_cast<int32_t>(value) & 7)));
                                                                        }
                                                                        else
                                                                        {
                                                                            if ((index_ == 65314))
                                                                            {
                                                                                (this->_noiseClockShift = static_cast<uint8_t>((static_cast<int32_t>(value) >> 4)));
                                                                                (this->_noiseWidthMode = ((static_cast<int32_t>(value) & 8) == 8));
                                                                                (this->_noiseDivisorCode = static_cast<uint8_t>((static_cast<int32_t>(value) & 7)));
                                                                            }
                                                                            else
                                                                            {
                                                                                if ((index_ == 65315))
                                                                                {
                                                                                    bool noiseTrigger = ((static_cast<int32_t>(value) & 128) == 128);
                                                                                    (this->_noiseLengthEnable = ((static_cast<int32_t>(value) & 64) == 64));
                                                                                    if (noiseTrigger)
                                                                                    {
                                                                                        (this->_soundOnOff |= 8);
                                                                                        (this->_noiseLengthCounter = ((uint8_t)0));
                                                                                        (this->_noiseVolume = this->_noiseInitVolume);
                                                                                        (this->_noiseEnvelopeCounter = static_cast<int32_t>(this->_noiseEnvelopePeriod));
                                                                                        (this->_noiseTimeSteps = 0.0);
                                                                                        if (this->_noiseWidthMode)
                                                                                        {
                                                                                            (this->_noiseLfsr = ((int16_t)127));
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            (this->_noiseLfsr = ((int16_t)32767));
                                                                                        }
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        (this->_soundOnOff &= 247);
                                                                                    }
                                                                                }
                                                                                else
                                                                                {
                                                                                    if ((index_ == 65316))
                                                                                    {
                                                                                        (this->_soundOutputLevel = value);
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        if ((index_ == 65317))
                                                                                        {
                                                                                            (this->_channelLeftRightControl = value);
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            if ((index_ == 65318))
                                                                                            {
                                                                                                (this->_soundOnOff = value);
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                if (((65328 <= index_) && (index_ <= 65343)))
                                                                                                {
                                                                                                    (this->_soundRegister->at((index_ - 65296)) = value);
                                                                                                    (this->_waveNibbles->at(((index_ - 65328) * 2)) = static_cast<uint8_t>((static_cast<int32_t>(value) >> 4)));
                                                                                                    (this->_waveNibbles->at((((index_ - 65328) * 2) + 1)) = static_cast<uint8_t>((static_cast<int32_t>(value) & 15)));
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

// ---- ObjColorJumpTile.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_sprites = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(3);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1339));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile::__ctor_Map_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t state) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_sprites = ::System::Array<::ProjectZ::InGame::Graphics::DictAtlasEntry*>::New(3);
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::None);
    (this->_sprites->at(0) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1339)));
    (this->_sprites->at(1) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1340)));
    (this->_sprites->at(2) = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1341)));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_startState = ::System::Math::Clamp(state, 0, 2));
    (this->_currentState = this->_startState);
    (this->_collisionRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, ::ProjectZ::InGame::Things::Values::TileSize, ::ProjectZ::InGame::Things::Values::TileSize));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_DictAtlasEntry_CPosition_Vector2(this->_sprites->at(this->_currentState), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1346, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    ::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent* drawComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(drawComponent));
    (this->_restoreCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(500, 1500)));
    (this->_objHole = ([&]() -> ::ProjectZ::InGame::GameObjects::Things::ObjHole* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjHole>())->__ctor_Map_i_i_i_i_Rectangle_i_i_i(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), static_cast<int32_t>(this->EntityPosition->get_Y()), 16, 14, ::Microsoft::Xna::Framework::Rectangle::get_Empty(), 0, 1, 0); __t2->set_IsActive(false); return __t2; }()));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objHole));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile::Update() -> void {
    bool fieldChange = ((this->_currentState != this->_startState) && (!(this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition())));
    if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
    {
        if (fieldChange)
        {
            this->OffsetState((this->_startState - this->_currentState));
        }
    }
    else
    {
        if (fieldChange)
        {
            (this->_restoreMode = true);
        }
        if (this->_restoreMode)
        {
            (this->_restoreCounter -= ::ProjectZ::Game1::DeltaTime);
            if ((this->_restoreCounter <= 0.0f))
            {
                (this->_restoreCounter = static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(350, 750)));
                this->OffsetState(-1);
                if ((this->_currentState == this->_startState))
                {
                    (this->_restoreMode = false);
                }
            }
        }
    }
    if ((this->_currentState == 3))
    {
        return;
    }
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, (this->_collisionRectangle).X, (this->_collisionRectangle).Y, (this->_collisionRectangle).Width, (this->_collisionRectangle).Height, ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        ::ProjectZ::InGame::GameObjects::ObjLink* link{};
        if ((((((link = dynamic_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(collidingObject)) != nullptr)) && (this->_collisionRectangle).Contains((link->get_Body()->BodyBox->Box).get_Center())) && link->get_Body()->IsGrounded))
        {
            link->StartJump();
            this->OffsetState(1);
        }
        else
        {
            ::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter* bonePutter{};
            ::ProjectZ::InGame::GameObjects::Base::Components::Component* __t1{};
            ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* bodyComponent{};
            if (((((bonePutter = dynamic_cast<::ProjectZ::InGame::GameObjects::Enemies::EnemyBonePutter*>(collidingObject)) != nullptr)) && (((bodyComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent*>((__t1 = collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index)))) != nullptr))))
            {
                if ((bonePutter->StartJump() && (this->_collisionRectangle).Contains((bodyComponent->BodyBox->Box).get_Center())))
                {
                    this->OffsetState(1);
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjColorJumpTile::OffsetState(int32_t offset) -> void {
    (this->_currentState += offset);
    (this->_currentState = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->_currentState, this->_startState, 3));
    if ((this->_currentState < 3))
    {
        this->_sprite->SetSprite(this->_sprites->at(this->_currentState));
    }
    (this->_sprite->IsVisible = (this->_currentState != 3));
    this->_objHole->set_IsActive((this->_currentState == 3));
}

// ---- ObjDungeonEntrance.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spriteName, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance* {
    this->_openSpeed = 40;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::ProjectZ::InGame::Graphics::DictAtlasEntry* sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(spriteName);
    if ((static_cast<::System::Object*>(sprite) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->SprEditorImage = sprite->Texture);
    (this->EditorIconSource = sprite->ScaledRectangle);
    (this->_strKey = strKey);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        (this->IsDead = true);
        return this;
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1365, __t1, [__t1]() -> void { __t1->OnKeyChange(); }); }()))));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal))); this->AddComponent(__t2, __t3); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1366, __t4, [__t4]() -> void { __t4->Update(); }); }()))));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_Texture2D_CPosition_Rectangle_Vector2(sprite->Texture, this->EntityPosition, sprite->ScaledRectangle, ::Microsoft::Xna::Framework::Vector2::get_Zero()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance::Update() -> void {
    if ((!this->_opening))
    {
        return;
    }
    (this->_counter -= ::ProjectZ::Game1::DeltaTime);
    (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    if ((this->_counter > 0.0f))
    {
        return;
    }
    (this->_counter += static_cast<float>(this->_openSpeed));
    if (((this->_sprite->SourceRectangle).Height > 0))
    {
        ((this->_sprite->SourceRectangle).Y++);
        ((this->_sprite->SourceRectangle).Height--);
        if (((this->_sprite->SourceRectangle).Height == 8))
        {
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1355), false, 1.0f, 0.0f, true, 0.0f);
        }
    }
    else
    {
        (this->_opening = false);
        (this->_isOpen = true);
        (this->_collisionComponent->IsActive = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance::Open() -> void {
    if (this->_isOpen)
    {
        return;
    }
    (this->_opening = true);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonEntrance::OnKeyChange() -> void {
    if (((!::System::String::IsNullOrEmpty(this->_strKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey), __S(73))))
    {
        this->Open();
    }
}

// ---- ObjDungeonOwl.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1364));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* signText) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::Microsoft::Xna::Framework::Rectangle sourceRectangle = ::ProjectZ::InGame::Graphics::Resources::SourceRectangle(__S(1364));
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, -16, 16, 16));
    (this->_signText = signText);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* interactBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 16.0f);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(interactBox, ([&]() { auto __t1 = this; return ::System::Delegate<bool()>::Method((intptr_t)1380, __t1, [__t1]() -> bool { return __t1->OnInteract(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor(interactBox, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawSpriteComponent>())->__ctor_Texture2D_CPosition_Rectangle_Vector2_i(::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, -16.0f), ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowSpriteComponent>())->__ctor_CSprite_Texture2D_CPosition_Rectangle_Vector2_Nullablef_Nullablef(static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>(nullptr), ::ProjectZ::InGame::Graphics::Resources::get_SprObjects(), this->EntityPosition, sourceRectangle, ::Microsoft::Xna::Framework::Vector2(0.0f, -16.0f), ::System::Nullable<float>(), ::System::Nullable<float>())));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjDungeonOwl::OnInteract() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_signText);
    return true;
}

// ---- ObjRoomDarkener.cs
auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener* {
    this->_lamps = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1386));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::__ctor_Map_i_i_f_f(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, float dark, float bright) -> ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener* {
    this->_lamps = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-16, -16, (::ProjectZ::InGame::Things::Values::FieldWidth + 32), (::ProjectZ::InGame::Things::Values::FieldHeight + 32)));
    (this->_roomRectangle = ::Microsoft::Xna::Framework::Rectangle(posX, posY, ::ProjectZ::InGame::Things::Values::FieldWidth, ::ProjectZ::InGame::Things::Values::FieldHeight));
    (this->_dark = dark);
    (this->_bright = bright);
    (this->_sprite = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1387)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1396, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    ([&]() { auto __t2 = ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index; auto __t3 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t4 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1397, __t4, [__t4](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t4->DrawLight(__a0); }); }())); (__t5->Layer = ::ProjectZ::InGame::Things::Values::LightLayer0); return __t5; }())); this->AddComponent(__t2, __t3); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::Init() -> void {
    this->Map->Objects->GetGameObjectsWithTag(this->_lamps, ::ProjectZ::InGame::Things::Values_GameObjectTag::Lamp, ((this->_roomRectangle).X + 8), ((this->_roomRectangle).Y + 8), ((this->_roomRectangle).Width - 16), ((this->_roomRectangle).Height - 16));
    if ((this->_lamps->get_Count() == 0))
    {
        (this->_state = this->_dark);
        this->RemoveComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index);
    }
    else
    {
        this->UpdateLampState(true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::Update() -> void {
    this->UpdateLampState(false);
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::UpdateLampState(bool instantTransition) -> void {
    int32_t onCount = 0;
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject : ::System::iter(*(this->_lamps)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjLamp* lamp{};
        if ((((lamp = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjLamp*>(gameObject)) != nullptr)))
        {
            if (lamp->IsOn())
            {
                (onCount++);
            }
        }
    }
    float targetState = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_dark, this->_bright, (static_cast<float>(onCount) / static_cast<float>(this->_lamps->get_Count())));
    if (instantTransition)
    {
        (this->_state = targetState);
    }
    else
    {
        float amount = ::System::Math::Clamp(((0.025f / ::System::Math::Abs((targetState - this->_state))) * ::ProjectZ::Game1::TimeMultiplier), 0.0f, 1.0f);
        (this->_state = ::Microsoft::Xna::Framework::MathHelper::Lerp(this->_state, targetState, amount));
    }
}

auto ::ProjectZ::InGame::GameObjects::Dungeon::ObjRoomDarkener::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::ProjectZ::InGame::Graphics::DrawHelper::DrawNormalized_SpriteBatch_DictAtlasEntry_Vector2_Color(spriteBatch, this->_sprite, this->EntityPosition->get_Position(), (::Microsoft::Xna::Framework::Color::get_Black() * this->_state));
}

// ---- EnemyBeamosProjectile.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamos* host, ::Microsoft::Xna::Framework::Vector2 position, ::Microsoft::Xna::Framework::Vector2 velocityTarget, bool isFirstProjectile) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-3, -3, 6, 6));
    (this->CanReset = false);
    (this->_host = host);
    (this->_isFirstProjectile = isFirstProjectile);
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__S(1055), this->EntityPosition, ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f)));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -1, -1, 2, 2, 8); (__t1->IgnoresZ = true); (__t1->IgnoreHoles = true); (__t1->Level = 1); (__t1->SimpleMovement = true); (__t1->VelocityTarget = velocityTarget); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)489, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_f_f((position).X, (position).Y))); (__t1->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal); return __t1; }()));
    (this->_damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -2.0f, -2.0f, 0.0f, 4.0f, 4.0f, 4.0f, false));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_damageCollider, ([&]() { auto __t5 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)490, __t5, [__t5](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t5->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(this->_damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 4); (__t8->OnDamage = ([&]() { auto __t9 = this; return ::System::Delegate<bool()>::Method((intptr_t)491, __t9, [__t9]() -> bool { return __t9->OnDamage(); }); }())); return __t8; }()))); this->AddComponent(__t6, __t7); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawCSpriteComponent>())->__ctor(this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)492, __t10, [__t10]() -> void { __t10->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::Update() -> void {
    if (this->_reflected)
    {
        ::ProjectZ::InGame::Things::Values_HitCollision collision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(::ProjectZ::InGame::Map::MapManager::ObjLink), this->EntityPosition->get_Position(), this->_damageCollider->Box, ::ProjectZ::InGame::Things::HitType::Bomb, 4, false, false);
        if (((collision & ::ProjectZ::InGame::Things::Values_HitCollision::Enemy) != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            this->DeleteProjectile(false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::OnDamage() -> bool {
    bool didDamage = this->_damageField->DamagePlayer();
    this->DeleteProjectile(didDamage);
    return didDamage;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision collision) -> void {
    this->DeleteProjectile(true);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::Neutralize() -> void {
    (this->_damageField->IsActive = false);
    (this->_sprite->IsVisible = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    bool hasMirrorShield = (::ProjectZ::Game1::GameManager->ShieldLevel == 2);
    if (((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact) && hasMirrorShield))
    {
        if ((!this->_reflected))
        {
            if (::ProjectZ::InGame::Map::MapManager::ObjLink->Reflected(-1, static_cast<::System::Array<bool>*>(nullptr)))
            {
                this->Reflect(direction);
            }
            else
            {
                this->DeleteProjectile(hasMirrorShield);
            }
        }
    }
    return false;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::Reflect(::Microsoft::Xna::Framework::Vector2 shieldDirection) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1023), true, 1.0f, 0.0f, false, 0.0f);
    (this->_reflected = true);
    (this->_damageField->IsActive = false);
    (this->_pushComponent->IsActive = false);
    (shieldDirection).Normalize();
    ::Microsoft::Xna::Framework::Vector2 incoming = this->_body->VelocityTarget;
    ::Microsoft::Xna::Framework::Vector2 reflected = ((incoming - ((2.0f * ::Microsoft::Xna::Framework::Vector2::Dot(incoming, shieldDirection)) * shieldDirection)) * 1.75f);
    (this->_body->VelocityTarget = reflected);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyBeamosProjectile::DeleteProjectile(bool showParticle) -> void {
    if (this->_isFirstProjectile)
    {
        if (showParticle)
        {
            ::ProjectZ::InGame::GameObjects::Effects::ObjAnimator* animation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, 0, 0, ::ProjectZ::InGame::Things::Values::LayerTop, __S(1056), __S(96), true);
            animation->EntityPosition->Set_Vector2((this->EntityPosition->get_Position() + (this->_body->VelocityTarget * ::ProjectZ::Game1::TimeMultiplier)));
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(animation));
        }
    }
    this->_host->_projectiles->Remove(this);
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
}

// ---- EnemyCardBoy.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy* {
    this->_changeTime = 250.0f;
    this->_walkSpeed = 0.5f;
    this->_startingCardIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1108));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::__ctor_Map_i_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t index_, ::System::String* key) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy* {
    this->_changeTime = 250.0f;
    this->_walkSpeed = 0.5f;
    this->_startingCardIndex = 0;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)607, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_index = index_);
    (this->_startingCardIndex = 0);
    if (::System::String::IsNullOrEmpty(key))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_key = key);
    (this->_keyRespawn = ::System::String::Concat(key, __S(1109)));
    (this->_isRespawn = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_key), __S(73)));
    if (this->_isRespawn)
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_keyRespawn, __S(7));
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(::System::String::Concat(this->_keyRespawn, ::System::ToStr(this->_index)));
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1110), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -16.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -10, 14, 10, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)608, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnCollision(__a0); }); }())); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048729)); (__t2->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Drag = 0.75f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)609, __t4, [__t4]() -> void { __t4->Update(); }); }()));
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)610, __t5, [__t5]() -> void { __t5->ToWalking(); }); }()), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalking = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)609, __t6, [__t6]() -> void { __t6->Update(); }); }()));
    stateWalking->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)611, __t7, [__t7]() -> void { __t7->ToIdle(); }); }()), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWaiting = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateDamage = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateDamage->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, ([&]() { auto __t8 = this; return ::System::Delegate<void(double)>::Method((intptr_t)612, __t8, [__t8](double __a0) -> void { __t8->DamageTick(__a0); }); }()), ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)613, __t9, [__t9]() -> void { __t9->FinishDamage(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1049), stateWalking);
    this->_aiComponent->States->Add(__S(677), stateDamage);
    this->_aiComponent->States->Add(__S(708), stateWaiting);
    this->_aiComponent->ChangeState(__S(96), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -15.0f, 0.0f, 16.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -7.0f, -14.0f, 0.0f, 14.0f, 13.0f, 8.0f, false);
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damgeField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t10, __t11); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)614, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)615, __t13, [__t13]() -> void { __t13->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t14 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)616, __t14, [__t14](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t14->OnPush(__a0, __a1); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowCSpriteComponent>())->__ctor(this->_sprite)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::GetCardValue(int32_t i) -> int32_t {
    return ::ProjectZ::Game1::GameManager->SaveManager->GetInt_s_i(::System::String::Concat(this->get_ActiveKey(), ::System::ToStr(i)), -1);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::SetSolved() -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->get_ActiveKey(), __S(73));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::Reset() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_changeCounter = (static_cast<float>(this->_startingCardIndex) * this->_changeTime));
    (this->_cardIndex = this->_startingCardIndex);
    this->ResetPuzzle();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::ToIdle() -> void {
    (this->_damgeField->IsActive = true);
    this->_aiComponent->ChangeState(__S(96), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::ToWalking() -> void {
    this->_aiComponent->ChangeState(__S(1049), false);
    (this->_dir = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_dir) * this->_walkSpeed));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::Update() -> void {
    (this->_changeCounter += ::ProjectZ::Game1::DeltaTime);
    if ((this->_changeCounter > (this->_changeTime * 4.0f)))
    {
        (this->_changeCounter -= (this->_changeTime * 4.0f));
    }
    (this->_cardIndex = static_cast<int32_t>((this->_changeCounter / this->_changeTime)));
    double time_ = this->_animator->get_FrameCounter();
    int32_t frame = this->_animator->get_CurrentFrameIndex();
    this->_animator->Play_s_i_d(::System::Prim<int32_t>::ToString((this->_cardIndex + 1)), frame, time_);
    (this->_animator->IsPlaying = ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::KeyChanged() -> void {
    if ((::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708)) && (this->GetCardValue(this->_index) == -1)))
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->get_ActiveKey()), __S(73)))
    {
        this->RemoveEntity();
    }
    else
    {
        this->CheckOther();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::RemoveEntity() -> void {
    if (this->_isRemoving)
    {
        return;
    }
    (this->_isRemoving = true);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 16), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 24), ::ProjectZ::InGame::Things::Values::LayerTop, __S(1111), __S(196), true)));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::System::String* strObject = static_cast<::System::String*>(nullptr);
    if ((this->_cardIndex == 0))
    {
        (strObject = __S(82));
    }
    else
    {
        if ((this->_cardIndex == 1))
        {
            (strObject = __S(77));
        }
    }
    if (!::System::String::op_Equality(strObject, static_cast<::System::String*>(nullptr)))
    {
        ::ProjectZ::InGame::GameObjects::Things::ObjItem* objItem = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 8), __S(691), static_cast<::System::String*>(nullptr), strObject, static_cast<::System::String*>(nullptr), true);
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(objItem));
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::CheckOther() -> void {
    bool resetBoys = true;
    bool allEqual = true;
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            int32_t value = this->GetCardValue(i);
            if ((value == -1))
            {
                (resetBoys = false);
            }
            if ((value != this->_cardIndex))
            {
                (allEqual = false);
            }
        }
    }
    if (((!allEqual) && resetBoys))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        {
            int32_t i = 0;
            for (; (i < 3); (i++))
            {
                ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(::System::String::Concat(this->get_ActiveKey(), ::System::ToStr(i)));
            }
        }
    }
    if (allEqual)
    {
        this->SetSolved();
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(685), true, 1.0f, 0.0f, false, 0.0f);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::AddDamage() -> void {
    this->_aiComponent->ChangeState(__S(677), false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_animator->IsPlaying = false);
    (this->_damgeField->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::DamageTick(double time_) -> void {
    (this->_sprite->SpriteShader = ((::System::fmod_(time_, 133.0) < 66.0) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::FinishDamage() -> void {
    (this->_sprite->SpriteShader = static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    this->_aiComponent->ChangeState(__S(708), false);
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(::System::String::Concat(this->get_ActiveKey(), ::System::ToStr(this->_index)), this->_cardIndex);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::ResetPuzzle() -> void {
    {
        int32_t i = 0;
        for (; (i < 3); (i++))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->RemoveInt(::System::String::Concat(this->get_ActiveKey(), ::System::ToStr(i)));
        }
    }
    ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(this->get_ActiveKey());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
    ((this->_body->Velocity).X = ((direction).X * 2.5f));
    ((this->_body->Velocity).Y = ((direction).Y * 2.5f));
    this->AddDamage();
    return ::ProjectZ::InGame::Things::Values_HitCollision::Enemy;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if ((type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
        if ((!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(677)) && !::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(708))))
        {
            this->AddDamage();
        }
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (!::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1049)))
    {
        return;
    }
    if ((direction == ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical))
    {
        ((this->_body->VelocityTarget).Y = 0.0f);
    }
    else
    {
        if ((direction == ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal))
        {
            ((this->_body->VelocityTarget).X = 0.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyCardBoy::get_ActiveKey() -> ::System::String* {
    return (this->_isRespawn ? this->_keyRespawn : this->_key);
}

// ---- EnemyKarakoro.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro* {
    this->_holeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Karakoro;
    this->_dropIndex = 0;
    this->red_karakoro_red = 255;
    this->red_karakoro_grn = 8;
    this->red_karakoro_blu = 42;
    this->grn_karakoro_red = 17;
    this->grn_karakoro_grn = 172;
    this->grn_karakoro_blu = 66;
    this->blu_karakoro_red = 25;
    this->blu_karakoro_grn = 132;
    this->blu_karakoro_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1189));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::__ctor_Map_i_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t colorIndex, ::System::String* strKey, ::System::String* strAllSetKey) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro* {
    this->_holeList = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Karakoro;
    this->_dropIndex = 0;
    this->red_karakoro_red = 255;
    this->red_karakoro_grn = 8;
    this->red_karakoro_blu = 42;
    this->grn_karakoro_red = 17;
    this->grn_karakoro_grn = 172;
    this->grn_karakoro_blu = 66;
    this->blu_karakoro_red = 25;
    this->blu_karakoro_grn = 132;
    this->blu_karakoro_blu = 255;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(1190));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_colors = ::System::Array<::Microsoft::Xna::Framework::Color>::Of({::Microsoft::Xna::Framework::Color(this->grn_karakoro_red, this->grn_karakoro_grn, this->grn_karakoro_blu), ::Microsoft::Xna::Framework::Color(this->red_karakoro_red, this->red_karakoro_grn, this->red_karakoro_blu), ::Microsoft::Xna::Framework::Color(this->blu_karakoro_red, this->blu_karakoro_grn, this->blu_karakoro_blu)}));
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 12)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -15, 24, 16));
    (this->CanReset = true);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)816, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_colorIndex = ::Microsoft::Xna::Framework::MathHelper::Clamp(colorIndex, 0, 2));
    (this->_strKey = strKey);
    (this->_strAllSetKey = strAllSetKey);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
    }
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1191), false));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t2->MoveCollision = ([&]() { auto __t3 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)817, __t3, [__t3](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t3->OnMoveCollision(__a0); }); }())); (__t2->HoleAbsorb = ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->OnHoleAbsorb(::Microsoft::Xna::Framework::Vector2::get_Zero(), 100.0f);
            return;
        })); (__t2->IgnoreHoles = true); (__t2->AbsorbPercentage = 0.9f); (__t2->CollisionTypes = static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(1048705)); (__t2->AvoidTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole); (__t2->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t2->Bounciness = 0.55f); (__t2->Drag = 0.9f); (__t2->DragAir = 1.0f); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWalk = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t4->Init = ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)818, __t5, [__t5]() -> void { __t5->InitWalk(); }); }())); return __t4; }());
    stateWalk->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 750, 1000)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateRotate = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t6->Init = ([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)819, __t7, [__t7]() -> void { __t7->InitRotate(); }); }())); return __t6; }());
    stateRotate->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(96), false);
            return;
        }), 500, 750)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)820, __t9, [__t9]() -> void { __t9->InitIdle(); }); }())); return __t8; }());
    stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t10 = this; return ::System::Delegate<void()>::Method((intptr_t)821, __t10, [__t10]() -> void { __t10->EndIdle(); }); }()), 250, 500)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateBall = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t11 = this; return ::System::Delegate<void()>::Method((intptr_t)822, __t11, [__t11]() -> void { __t11->UpdateBall(); }); }())); (__t12->Init = ([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)823, __t13, [__t13]() -> void { __t13->InitBall(); }); }())); return __t12; }());
    stateBall->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(3300, static_cast<::System::Delegate<void(double)>*>(nullptr), ::System::Delegate<void()>::New({static_cast<::System::Object*>(this)}, [=, this]() -> void
        {
            this->_aiComponent->ChangeState(__S(697), false);
            return;
        }), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateCarried = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t14->Init = ([&]() { auto __t15 = this; return ::System::Delegate<void()>::Method((intptr_t)824, __t15, [__t15]() -> void { __t15->InitCarried(); }); }())); return __t14; }());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateShake = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t16->Init = ([&]() { auto __t17 = this; return ::System::Delegate<void()>::Method((intptr_t)825, __t17, [__t17]() -> void { __t17->InitShake(); }); }())); return __t16; }());
    stateShake->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(900, ([&]() { auto __t18 = this; return ::System::Delegate<void(double)>::Method((intptr_t)826, __t18, [__t18](double __a0) -> void { __t18->ShakeTick(__a0); }); }()), ([&]() { auto __t19 = this; return ::System::Delegate<void()>::Method((intptr_t)827, __t19, [__t19]() -> void { __t19->ShakeEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHoleJump = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t20->Init = ([&]() { auto __t21 = this; return ::System::Delegate<void()>::Method((intptr_t)828, __t21, [__t21]() -> void { __t21->InitHoleJump(); }); }())); return __t20; }());
    stateHoleJump->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(350, ([&]() { auto __t22 = this; return ::System::Delegate<void(double)>::Method((intptr_t)829, __t22, [__t22](double __a0) -> void { __t22->HoleJumpTick(__a0); }); }()), ([&]() { auto __t23 = this; return ::System::Delegate<void()>::Method((intptr_t)830, __t23, [__t23]() -> void { __t23->HoleJumpEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateHole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateWrongHole = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0();
    stateWrongHole->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(400, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t24 = this; return ::System::Delegate<void()>::Method((intptr_t)831, __t24, [__t24]() -> void { __t24->EndWrongHole(); }); }()), true)));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(232), stateWalk);
    this->_aiComponent->States->Add(__S(908), stateRotate);
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1192), stateBall);
    this->_aiComponent->States->Add(__S(1193), stateCarried);
    this->_aiComponent->States->Add(__S(697), stateShake);
    this->_aiComponent->States->Add(__S(1194), stateHoleJump);
    this->_aiComponent->States->Add(__S(1195), stateHole);
    this->_aiComponent->States->Add(__S(1196), stateWrongHole);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t25 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, this->_sprite, this->_lives, this->_dropIndex, true, false, 396); (__t25->SpawnPowerups = false); (__t25->HitMultiplierX = 2.5f); (__t25->HitMultiplierY = 2.5f); return __t25; }()));
    this->_aiComponent->ChangeState(((::ProjectZ::Game1::RandomNumber->Next(0, 2) == 0) ? __S(96) : __S(232)), false);
    this->_aiComponent->ChangeState(__S(232), false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -8.0f, 0.0f, 6.0f, 6.0f, 4.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* pushableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -8.0f, -14.0f, 0.0f, 16.0f, 14.0f, 8.0f, false);
    if ((!::System::String::IsNullOrEmpty(this->_strAllSetKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t26 = this; return ::System::Delegate<void()>::Method((intptr_t)832, __t26, [__t26]() -> void { __t26->OnKeyChange(); }); }()))));
    }
    ([&]() { auto __t27 = ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent::Index; auto __t28 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_carriableComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent* { auto __t32 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::CarriableComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CRectangle>())->__ctor_CPosition_Rectangle_b(this->EntityPosition, ::Microsoft::Xna::Framework::Rectangle(-8, -15, 16, 16), false), ([&]() { auto __t29 = this; return ::System::Delegate<::Microsoft::Xna::Framework::Vector3()>::Method((intptr_t)833, __t29, [__t29]() -> ::Microsoft::Xna::Framework::Vector3 { return __t29->CarryInit(); }); }()), ([&]() { auto __t30 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector3)>::Method((intptr_t)834, __t30, [__t30](::Microsoft::Xna::Framework::Vector3 __a0) -> bool { return __t30->CarryUpdate(__a0); }); }()), ([&]() { auto __t31 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Vector2)>::Method((intptr_t)835, __t31, [__t31](::Microsoft::Xna::Framework::Vector2 __a0) -> void { __t31->CarryThrow(__a0); }); }())); (__t32->IsInstant = true); (__t32->StartGrabbing = ([&]() { auto __t33 = this; return ::System::Delegate<void()>::Method((intptr_t)836, __t33, [__t33]() -> void { __t33->StartGrabbing(); }); }())); (__t32->IsActive = false); return __t32; }()))); this->AddComponent(__t27, __t28); }());
    ([&]() { auto __t34 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t35 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_boxCollision = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent* { auto __t36 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -8.0f, -14.0f, 16.0f, 14.0f, 8.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Enemy); (__t36->IsActive = false); return __t36; }()))); this->AddComponent(__t34, __t35); }());
    ([&]() { auto __t37 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t38 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageBox, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t37, __t38); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableBox, ([&]() { auto __t39 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)837, __t39, [__t39](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t39->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(pushableBox, ([&]() { auto __t40 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)838, __t40, [__t40](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t40->OnPush(__a0, __a1); }); }()))));
    ([&]() { auto __t41 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t42 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_DrawFunc_i(this->_body, ([&]() { auto __t43 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)839, __t43, [__t43](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t43->DrawSprite(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerPlayer)))); this->AddComponent(__t41, __t42); }());
    ([&]() { auto __t44 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t45 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent* { auto __t46 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite); (__t46->Height = ::System::Nullable<float>((float)(1.0f))); (__t46->Rotation = ::System::Nullable<float>((float)(0.1f))); (__t46->ShadowWidth = 10); (__t46->ShadowHeight = 5); return __t46; }())))); this->AddComponent(__t44, __t45); }());
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::Reset() -> void {
    if ((static_cast<::System::Object*>(this->_hole) != static_cast<::System::Object*>(nullptr)))
    {
        this->_hole->set_IsActive(true);
    }
    (this->_inHole = false);
    (this->_body->IsActive = true);
    (this->_boxCollision->IsActive = false);
    (this->_carriableComponent->IsActive = false);
    (this->_shadowComponent->IsActive = true);
    this->_aiComponent->ChangeState(__S(232), false);
    this->_aiComponent->ChangeState(__S(232), false);
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::OnKeyChange() -> void {
    if (::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_strAllSetKey, __S(7)), __S(73)))
    {
        this->Despawn();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::Despawn() -> void {
    if ((static_cast<::System::Object*>(this->_hole) != static_cast<::System::Object*>(nullptr)))
    {
        this->_hole->set_IsActive(true);
    }
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), (static_cast<int32_t>(this->EntityPosition->get_Y()) - 16), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(688), __S(196), true)));
    this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(7));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::UpdateBall() -> void {
    if (this->_throwDamage)
    {
        ::ProjectZ::Base::Box box = this->_body->BodyBox->Box;
        ::ProjectZ::InGame::Things::Values_HitCollision hitCollision = this->Map->Objects->Hit_GameObject_Vector2_Box_HitType_i_b_b(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), (box).get_Center(), box, ::ProjectZ::InGame::Things::HitType::ThrownObject, 2, false, true);
        if ((hitCollision != static_cast<::ProjectZ::InGame::Things::Values_HitCollision>(0)))
        {
            ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
            ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::EndIdle() -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDistance = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if (((playerDistance).Length() < 38.0f))
    {
        this->_aiComponent->ChangeState(__S(908), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(232), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitRotate() -> void {
    int32_t lastFrame = this->_animator->get_CurrentFrameIndex();
    if (::System::String::op_Equality(this->_animator->get_CurrentAnimation()->Id, __S(908)))
    {
        this->_animator->Continue();
    }
    else
    {
        this->_animator->Play_s(__S(908));
        int32_t directionFrame = this->_direction;
        if ((directionFrame == 1))
        {
            (directionFrame = 2);
        }
        if ((directionFrame == 2))
        {
            (directionFrame = 1);
        }
        this->_animator->SetFrame(((directionFrame * 2) + lastFrame));
    }
    ::Microsoft::Xna::Framework::Vector2 direction = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->EntityPosition->get_Position());
    if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (direction).Normalize();
    }
    (this->_body->VelocityTarget = (direction * 0.85f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitCarried() -> void {
    if (::System::String::op_Equality(this->_aiComponent->LastStateId, __S(697)))
    {
        ((this->_sprite->DrawOffset).X = this->_initShakeSpriteOffsetX);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitBall() -> void {
    (this->_carriableComponent->IsActive = true);
    (this->_damageField->IsActive = false);
    (this->_body->IgnoreHoles = false);
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    this->_animator->Play_s(__S(1192));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitWalk() -> void {
    (this->_direction = ::ProjectZ::Game1::RandomNumber->Next(0, 4));
    (this->_body->VelocityTarget = (::ProjectZ::InGame::GameObjects::Base::AnimationHelper::DirectionOffset->at(this->_direction) * 0.25f));
    this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(this->_direction)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitIdle() -> void {
    this->_animator->Pause();
    (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
    if (this->_smallBody)
    {
        ::ProjectZ::Base::Box box = ::ProjectZ::Base::Box(((this->EntityPosition->get_Position()).X - 7.0f), ((this->EntityPosition->get_Position()).Y - 12.0f), 0.0f, 14.0f, 12.0f, 8.0f);
        ::ProjectZ::Base::Box cBox = ::ProjectZ::Base::Box::Empty;
        if ((!this->Map->Objects->Collision_Box_Box_CollisionTypes_CollisionTypes_i_i_BoxR(box, ::ProjectZ::Base::Box::Empty, this->_body->CollisionTypes, this->_body->CollisionTypesIgnore, 0, this->_body->Level, cBox)))
        {
            (this->_smallBody = false);
            this->_body->set_OffsetX(-7.0f);
            this->_body->set_OffsetY(-12.0f);
            this->_body->set_Width(14.0f);
            this->_body->set_Height(12.0f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitShake() -> void {
    (this->_initShakeSpriteOffsetX = (this->_sprite->DrawOffset).X);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::ShakeTick(double counter) -> void {
    ((this->_sprite->DrawOffset).X = (this->_initShakeSpriteOffsetX + (static_cast<float>(::System::Math::Sin(((((900.0 - counter) / 1000.0) * 15.0) * 3.141592653589793))) * 2.0f)));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::ShakeEnd() -> void {
    (this->_isThrown = false);
    (this->_carriableComponent->Thrown = false);
    (this->_carriableComponent->IsActive = false);
    (this->_damageField->IsActive = true);
    (this->_body->IgnoreHoles = true);
    ((this->_sprite->DrawOffset).X = this->_initShakeSpriteOffsetX);
    this->_aiComponent->ChangeState(__S(232), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::StartGrabbing() -> void {
    if (this->_isThrown)
    {
        (::ProjectZ::InGame::Map::MapManager::ObjLink->CurrentState = ::ProjectZ::InGame::GameObjects::ObjLink_State::Idle);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::CarryInit() -> ::Microsoft::Xna::Framework::Vector3 {
    if ((this->_claimedHole && (static_cast<::System::Object*>(this->_hole) != static_cast<::System::Object*>(nullptr))))
    {
        this->_hole->set_IsActive(true);
        (this->_claimedHole = false);
    }
    (this->_inHole = false);
    (this->_smallBody = true);
    this->_body->set_OffsetX(-4.0f);
    this->_body->set_OffsetY(-10.0f);
    this->_body->set_Width(8.0f);
    this->_body->set_Height(10.0f);
    (this->_body->IsActive = false);
    this->_aiComponent->ChangeState(__S(1193), false);
    return this->EntityPosition->ToVector3();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::CarryUpdate(::Microsoft::Xna::Framework::Vector3 newPosition) -> bool {
    if ((!(this->_body->FieldRectangle).Contains_RectangleF(::ProjectZ::Base::RectangleF(((newPosition).X + this->_body->get_OffsetX()), ((newPosition).Y + this->_body->get_OffsetY()), this->_body->get_Width(), this->_body->get_Height()))))
    {
        return false;
    }
    this->EntityPosition->set_X((newPosition).X);
    this->EntityPosition->set_Y((newPosition).Y);
    (this->EntityPosition->Z = (newPosition).Z);
    this->EntityPosition->NotifyListeners();
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::CarryThrow(::Microsoft::Xna::Framework::Vector2 velocity) -> void {
    this->_aiComponent->ChangeState(__S(1192), false);
    (this->_throwDamage = true);
    (this->_isThrown = true);
    (this->_carriableComponent->Thrown = true);
    (this->_body->IsActive = true);
    (this->_body->IsGrounded = false);
    (this->_body->JumpStartHeight = 0.0f);
    float throwMultiplier = 0.75f;
    ((this->_body->Velocity).X = ((velocity).X * throwMultiplier));
    ((this->_body->Velocity).Y = ((velocity).Y * throwMultiplier));
    ((this->_body->Velocity).Z = 1.0f);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::InitHoleJump() -> void {
    (this->_boxCollision->IsActive = false);
    (this->_inHole = true);
    (this->_carriableComponent->IsActive = false);
    (this->_body->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::HoleJumpTick(double counter) -> void {
    float lerpAmount = (1.0f - static_cast<float>((counter / 350.0)));
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(this->_holeStartPosition, this->_holeTargetPosition, lerpAmount);
    this->EntityPosition->Set_Vector2(newPosition);
    (this->EntityPosition->Z = (::System::MathF::Sin((lerpAmount * 3.1415927f)) * 8.0f));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::HoleJumpEnd() -> void {
    this->HoleJumpTick(0.0);
    if ((this->_hole->Color == this->_colorIndex))
    {
        (this->_claimedHole = false);
        if ((!::System::String::IsNullOrEmpty(this->_strKey)))
        {
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(this->_strKey, __S(73));
        }
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1195), false);
    }
    else
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(35), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1196), false);
    }
    this->EntityPosition->Set_Vector2(this->_holeTargetPosition);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::EndWrongHole() -> void {
    (this->_claimedHole = false);
    (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerPlayer);
    (this->_shadowComponent->IsActive = true);
    (this->_boxCollision->IsActive = false);
    this->_hole->set_IsActive(true);
    (this->_inHole = false);
    (this->_carriableComponent->IsActive = true);
    (this->_body->IsActive = true);
    ((this->_body->Velocity).X = ((((this->_body->FieldRectangle).get_Center()).X < this->EntityPosition->get_X()) ? -1.25f : 1.25f));
    ((this->_body->Velocity).Z = 1.75f);
    this->_aiComponent->ChangeState(__S(1192), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::OnHoleAbsorb(::Microsoft::Xna::Framework::Vector2 direction, float percentage) -> void {
    if ((((!this->_inHole) && (percentage > 0.5f)) && ::System::String::op_Equality(this->_aiComponent->CurrentStateId, __S(1192))))
    {
        ::ProjectZ::Base::Box bodyBox = this->_body->BodyBox->Box;
        this->_holeList->Clear();
        this->Map->Objects->GetComponentList(this->_holeList, static_cast<int32_t>((bodyBox).X), static_cast<int32_t>((bodyBox).Y), static_cast<int32_t>((bodyBox).Width), static_cast<int32_t>((bodyBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Mask);
        for (::ProjectZ::InGame::GameObjects::Base::GameObject* gameObjectHole : ::System::iter(*(this->_holeList)))
        {
            ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent* collisionComponent = dynamic_cast<::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent*>(gameObjectHole->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index));
            ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
            if ((((static_cast<::System::Object*>(collisionComponent) == static_cast<::System::Object*>(nullptr)) || ((collisionComponent->CollisionType & ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole) == static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(0))) || (!collisionComponent->Collision->Invoke(bodyBox, 0, 0, collidingBox))))
            {
                continue;
            }
            ::ProjectZ::InGame::GameObjects::Things::ObjHole* holeObject{};
            if ((((holeObject = dynamic_cast<::ProjectZ::InGame::GameObjects::Things::ObjHole*>(gameObjectHole)) != nullptr)))
            {
                (this->_hole = holeObject);
                this->_hole->set_IsActive(false);
                (this->_claimedHole = true);
                (this->_carriableComponent->IsActive = false);
                (this->_holeStartPosition = this->EntityPosition->get_Position());
                (this->_holeTargetPosition = ::Microsoft::Xna::Framework::Vector2((holeObject->Center).X, ((holeObject->Center).Y + 8.0f)));
                (this->_shadowComponent->IsActive = false);
                (this->_drawComponent->Layer = ::ProjectZ::InGame::Things::Values::LayerBottom);
                this->_aiComponent->ChangeState(__S(1194), false);
                return;
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::DrawSprite(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    this->_sprite->Draw(spriteBatch);
    int32_t sourceX = (this->_sprite->SourceRectangle).X;
    ((this->_sprite->SourceRectangle).X += static_cast<int32_t>((28.0f / this->_sprite->Scale)));
    (this->_sprite->Color = this->_colors->at(this->_colorIndex));
    this->_sprite->Draw(spriteBatch);
    ((this->_sprite->SourceRectangle).X = sourceX);
    (this->_sprite->Color = ::Microsoft::Xna::Framework::Color::get_White());
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* originObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((this->_damageState->IsInDamageState() || (static_cast<::System::Object*>(originObject) == static_cast<::System::Object*>(this))))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((!this->_inHole))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(682), true, 1.0f, 0.0f, false, 0.0f);
        this->_aiComponent->ChangeState(__S(1192), false);
        this->_damageState->HitKnockBack(originObject, direction, hitType, pieceOfPower, false);
        return ::ProjectZ::InGame::Things::Values_HitCollision::Blocking;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::ThrownObject))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if ((hitType == ::ProjectZ::InGame::Things::HitType::Bow))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::Repelling;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::None;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    if (((!this->_inHole) && (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(((direction).X * 2.5f), ((direction).Y * 2.5f), (this->_body->Velocity).Z));
    }
    return true;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::OnMoveCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Horizontal) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).X = ((-(this->_body->Velocity).X) * 0.5f));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Vertical) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        ((this->_body->Velocity).Y = ((-(this->_body->Velocity).Y) * 0.5f));
    }
    if (((direction & ::ProjectZ::InGame::Things::Values_BodyCollision::Floor) != static_cast<::ProjectZ::InGame::Things::Values_BodyCollision>(0)))
    {
        (this->_throwDamage = false);
        (this->_isThrown = false);
        (this->_carriableComponent->Thrown = false);
        if (((this->_body->Velocity).Z == 0.0f))
        {
            (this->_body->Velocity *= 0.5f);
        }
        else
        {
            ((this->_body->Velocity).X *= 0.8f);
            ((this->_body->Velocity).Y *= 0.8f);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyKarakoro::get_Sprite() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* {
    return this->_sprite;
}

// ---- EnemyVacuum.cs
auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Vacuum;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1311));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::__ctor_Map_i_i_s_s_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* roomName, ::System::String* entryId, bool isPusher) -> ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum* {
    this->_collidingObjects = ::System::gc_new<::System::Collections::Generic::List<::ProjectZ::InGame::GameObjects::Base::GameObject*>>();
    this->_lives = ::ProjectZ::InGame::GameObjects::EnemyLives::Vacuum;
    this->_dropIndex = 2;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Trap);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->ResetPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->CanReset = false);
    (this->OnReset = ([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1248, __t1, [__t1]() -> void { __t1->Reset(); }); }()));
    (this->_roomName = roomName);
    (this->_entryId = entryId);
    (this->_isPusher = isPusher);
    (this->_rangeBox = map->GetFieldBox_i_i_i_i(posX, posY, 64, (isPusher ? 0 : 8)));
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    (this->_limitRectangle = ::Microsoft::Xna::Framework::Rectangle(((this->_fieldRectangle).X + 15), ((this->_fieldRectangle).Y + 15), ((this->_fieldRectangle).Width - 30), ((this->_fieldRectangle).Height - 30)));
    (this->_absorbBox = ::ProjectZ::Base::Box(static_cast<float>(posX), static_cast<float>(posY), 0.0f, 16.0f, 16.0f, 32.0f));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1312), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2(-8.0f, -8.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -7, 14, 14, 8); (__t2->IgnoreHoles = true); return __t2; }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t3->Init = ([&]() { auto __t4 = this; return ::System::Delegate<void()>::Method((intptr_t)1249, __t4, [__t4]() -> void { __t4->InitIdle(); }); }())); return __t3; }());
    if (this->_isPusher)
    {
        stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(1000, static_cast<::System::Delegate<void(double)>*>(nullptr), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1250, __t5, [__t5]() -> void { __t5->ToVacuum(); }); }()), true)));
    }
    else
    {
        stateIdle->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerRandomTime>())->__ctor(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1250, __t6, [__t6]() -> void { __t6->ToVacuum(); }); }()), 1000, 1500)));
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateVacuum = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1251, __t7, [__t7]() -> void { __t7->UpdateVacuum(); }); }())); (__t8->Init = ([&]() { auto __t9 = this; return ::System::Delegate<void()>::Method((intptr_t)1252, __t9, [__t9]() -> void { __t9->InitVacuum(); }); }())); return __t8; }());
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(1311), stateVacuum);
    (this->_damageState = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiDamageState>())->__ctor(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this), this->_body, this->_aiComponent, sprite, this->_lives, this->_dropIndex, true, true, 396); (__t10->MoveBody = false); (__t10->ExplosionOffsetY = 4); (__t10->OnDeath = ([&]() { auto __t11 = this; return ::System::Delegate<void(bool)>::Method((intptr_t)1253, __t11, [__t11](bool __a0) -> void { __t11->OnDeath(__a0); }); }())); return __t10; }()));
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t12 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1254, __t12, [__t12](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t12->OnHit(__a0, __a1, __a2, __a3, __a4); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1255, __t13, [__t13]() -> void { __t13->UpdateLeaveRoom(); }); }()))));
    if ((!this->_isPusher))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BoxCollisionComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_f_f_f_f_f_f(static_cast<float>((posX + 3)), static_cast<float>((posY + 2)), 0.0f, 10.0f, 12.0f, 16.0f), ::ProjectZ::InGame::Things::Values_CollisionTypes::Hole)));
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle((posX + 6), (posY + 6), 4, 4), ([&]() { auto __t14 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1256, __t14, [__t14](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t14->OnCollision(__a0); }); }()))));
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::Reset() -> void {
    this->_aiComponent->ChangeState(__S(96), false);
    this->_aiComponent->ChangeState(__S(96), false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if (((((((hitType == ::ProjectZ::InGame::Things::HitType::Hookshot) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicRod)) || (hitType == ::ProjectZ::InGame::Things::HitType::MagicPowder)) || (hitType == ::ProjectZ::InGame::Things::HitType::Bow)) || (hitType == ::ProjectZ::InGame::Things::HitType::SwordShot)) || (hitType == ::ProjectZ::InGame::Things::HitType::Boomerang)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    this->EndRotation();
    return this->_damageState->OnHit(gameObject, direction, hitType, damage, false);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::UpdateLeaveRoom() -> void {
    if ((this->_isRotating && (!(this->_limitRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))))
    {
        this->EndRotation();
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    (Link->HoleResetRoom = this->_roomName);
    (Link->HoleResetEntryId = this->_entryId);
    (Link->MapTransitionStart = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (Link->MapTransitionEnd = ::System::Nullable<::Microsoft::Xna::Framework::Vector2>{});
    (Link->Direction = 1);
    this->EndRotation();
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::ToVacuum() -> void {
    if ((this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()))
    {
        this->_aiComponent->ChangeState(__S(1311), false);
    }
    else
    {
        this->_aiComponent->ChangeState(__S(96), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::InitIdle() -> void {
    if ((!this->_isPusher))
    {
        this->EndRotation();
    }
    this->_animator->Play_s(__S(96));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::InitVacuum() -> void {
    this->_animator->Play_s(__S(1311));
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::UpdateVacuum() -> void {
    if ((!this->_animator->IsPlaying))
    {
        this->_aiComponent->ChangeState(__S(96), false);
        return;
    }
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1313), false, 1.0f, 0.0f, false, 0.0f);
    this->_collidingObjects->Clear();
    this->Map->Objects->GetComponentList(this->_collidingObjects, static_cast<int32_t>((this->_rangeBox).X), static_cast<int32_t>((this->_rangeBox).Y), static_cast<int32_t>((this->_rangeBox).Width), static_cast<int32_t>((this->_rangeBox).Height), ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Mask);
    for (::ProjectZ::InGame::GameObjects::Base::GameObject* collidingObject : ::System::iter(*(this->_collidingObjects)))
    {
        if ((static_cast<::System::Object*>(collidingObject) == static_cast<::System::Object*>(this)))
        {
            continue;
        }
        ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* body = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(collidingObject->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index));
        if (((collidingObject->Tags == ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy) && (this->_absorbBox).Contains_Box(body->BodyBox->Box)))
        {
            this->Map->Objects->DeleteObjects->Add(collidingObject);
            continue;
        }
        if ((body->IsAbsorbed || (!(this->_rangeBox).Contains_Box(body->BodyBox->Box))))
        {
            continue;
        }
        ::Microsoft::Xna::Framework::Vector2 direction = (this->EntityPosition->get_Position() - (body->BodyBox->Box).get_Center());
        if ((direction != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
        {
            (direction).Normalize();
        }
        if (this->_isPusher)
        {
            float distance = ((this->EntityPosition->get_Position() - body->Position->get_Position())).Length();
            float multiplier = ::System::Math::Clamp(((112.0f - distance) / 16.0f), 0.0f, 1.5f);
            ((body->AdditionalMovementVT).X = ((-multiplier) * (direction).X));
            ((body->AdditionalMovementVT).Y = ((-multiplier) * (direction).Y));
        }
        else
        {
            if ((dynamic_cast<::ProjectZ::InGame::GameObjects::ObjLink*>(collidingObject) != nullptr))
            {
                (this->_isRotating = true);
                ::ProjectZ::InGame::Map::MapManager::ObjLink->RotatePlayer();
            }
            ((body->AdditionalMovementVT).X = (0.5f * (direction).X));
            ((body->AdditionalMovementVT).Y = (0.5f * (direction).Y));
        }
        (body->DisableVelocityTargetMultiplier = true);
    }
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::OnDeath(bool pieceOfPower) -> void {
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuumRespawner>())->__ctor(this->Map, (static_cast<int32_t>(this->ResetPosition->get_X()) - 8), (static_cast<int32_t>(this->ResetPosition->get_Y()) - 8), this->_roomName, this->_entryId, this->_isPusher, ::ProjectZ::Base::RectangleF::op_Implicit(this->_fieldRectangle))));
    this->_damageState->BaseOnDeath(pieceOfPower);
}

auto ::ProjectZ::InGame::GameObjects::Enemies::EnemyVacuum::EndRotation() -> void {
    (this->_isRotating = false);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StopRotating();
}

// ---- MBossRollingBonesBone.cs
auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::__ctor(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offset) -> ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    ::Microsoft::Xna::Framework::Rectangle fieldRectangle = map->GetField_i_i_i(posX, posY, 16);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(((fieldRectangle).X + offset)), static_cast<float>((fieldRectangle).Y), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 96));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2494), false));
    this->_animator->Play_s(__S(96));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, 2, 0, 12, 96, 8); (__t1->MoveCollision = ([&]() { auto __t2 = this; return ::System::Delegate<void(::ProjectZ::InGame::Things::Values_BodyCollision)>::Method((intptr_t)1931, __t2, [__t2](::ProjectZ::InGame::Things::Values_BodyCollision __a0) -> void { __t2->OnCollision(__a0); }); }())); (__t1->AbsorbPercentage = 0.75f); (__t1->Drag = 1.0f); (__t1->DragAir = 1.0f); return __t1; }()));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 0.0f, 0.0f, 0.0f, 16.0f, 96.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, 2.0f, 0.0f, 0.0f, 12.0f, 96.0f, 4.0f, false);
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_hitComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::HittableComponent>())->__ctor(hittableCollider, ([&]() { auto __t5 = this; return ::System::Delegate<::ProjectZ::InGame::Things::Values_HitCollision(::ProjectZ::InGame::GameObjects::Base::GameObject*, ::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::Things::HitType, int32_t, bool)>::Method((intptr_t)1932, __t5, [__t5](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0, ::Microsoft::Xna::Framework::Vector2 __a1, ::ProjectZ::InGame::Things::HitType __a2, int32_t __a3, bool __a4) -> ::ProjectZ::InGame::Things::Values_HitCollision { return __t5->OnHit(__a0, __a1, __a2, __a3, __a4); }); }())))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t6 = ::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent::Index; auto __t7 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_damageField = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DamageFieldComponent>())->__ctor(damageCollider, ::ProjectZ::InGame::Things::HitType::Enemy, 2))); this->AddComponent(__t6, __t7); }());
    ([&]() { auto __t8 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t9 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(this->_body->BodyBox, ([&]() { auto __t10 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1933, __t10, [__t10](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t10->OnPush(__a0, __a1); }); }())); (__t11->RepelMultiplier = 2.0f); return __t11; }()))); this->AddComponent(__t8, __t9); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t12 = this; return ::System::Delegate<void()>::Method((intptr_t)1934, __t12, [__t12]() -> void { __t12->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t13 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1935, __t13, [__t13](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t13->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::Push(int32_t direction) -> void {
    (this->_hasCollided = false);
    ((this->_body->Velocity).X = ((direction == 0) ? -1.0f : 1.0f));
    this->_animator->Play_s(__S(833));
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::bossDeath() -> void {
    (this->_damageField->IsActive = false);
    (this->_hitComponent->IsActive = false);
    (this->_pushComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::Delete() -> void {
    (this->_isDying = true);
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::OnHit(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject, ::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::Things::HitType hitType, int32_t damage, bool pieceOfPower) -> ::ProjectZ::InGame::Things::Values_HitCollision {
    if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsGrounded()))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    if (((hitType & ::ProjectZ::InGame::Things::HitType::Sword) == static_cast<::ProjectZ::InGame::Things::HitType>(0)))
    {
        return ::ProjectZ::InGame::Things::Values_HitCollision::None;
    }
    return ::ProjectZ::InGame::Things::Values_HitCollision::RepellingParticle;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::Update() -> void {
    this->_animator->Update();
    if (this->_isDying)
    {
        (this->_deathCount += ::ProjectZ::Game1::DeltaTime);
        if ((this->_deathCount > static_cast<float>((this->_deathState * 75))))
        {
            (this->_deathState++);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1197), true, 1.0f, 0.0f, false, 0.0f);
            this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Effects::ObjAnimator>())->__ctor_Map_i_i_i_s_s_b(this->Map, static_cast<int32_t>(this->EntityPosition->get_X()), (static_cast<int32_t>(this->EntityPosition->get_Y()) + ((6 - this->_deathState) * 16)), ::ProjectZ::InGame::Things::Values::LayerBottom, __S(688), __S(196), true)));
            if ((this->_deathState >= 6))
            {
                this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            }
        }
    }
    if (((::System::Math::Abs((this->_body->Velocity).X) > 0.05f) && (!this->_hasCollided)))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(2495), false, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_hasCollided)
    {
        ((this->_body->Velocity).X *= static_cast<float>(::System::Math::Pow(0.949999988079071, static_cast<double>(::ProjectZ::Game1::TimeMultiplier))));
        if ((::System::Math::Abs((this->_body->Velocity).X) < (0.15f * ::ProjectZ::Game1::TimeMultiplier)))
        {
            ((this->_body->Velocity).X = 0.0f);
            this->_animator->Play_s(__S(96));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    {
        int32_t i = 0;
        for (; (i < 6); (i++))
        {
            if ((i < (6 - this->_deathState)))
            {
                this->_animator->Draw(spriteBatch, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), (this->EntityPosition->get_Y() + static_cast<float>((16 * i)))), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    return true;
}

auto ::ProjectZ::InGame::GameObjects::MidBoss::MBossRollingBonesBone::OnCollision(::ProjectZ::InGame::Things::Values_BodyCollision direction) -> void {
    ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1006), true, 1.0f, 0.0f, false, 0.0f);
    if (::ProjectZ::InGame::Things::GameSettings::ScreenShake)
    {
        ::ProjectZ::Game1::GameManager->ShakeScreen(650, 1.75f, 0.0f, 6.5f, 0.0f, 1, 1);
    }
    ((this->_body->Velocity).X = (-(this->_body->Velocity).X));
    (this->_hasCollided = true);
}

// ---- ObjBallChildrenAttacked.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2517));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    if ((!::System::String::IsNullOrEmpty(spawnCondition)))
    {
        ::ProjectZ::InGame::SaveLoad::ConditionNode* condition = ::ProjectZ::InGame::SaveLoad::SaveCondition::GetConditionNode(spawnCondition);
        if ((!condition->Check()))
        {
            (this->IsDead = true);
            return this;
        }
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -16, 16, 16));
    if ((static_cast<::System::Object*>(map) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    }
    (this->_centerPosition = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((posX + 24)), static_cast<float>(posY)));
    (this->_firstPerson = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, posX, posY, static_cast<::System::String*>(nullptr), __S(2518), __S(2519), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10), false, 32));
    (this->_secondPerson = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPersonNew>())->__ctor_Map_i_i_s_s_s_s_Rectangle_b_i(this->Map, (posX + 48), posY, static_cast<::System::String*>(nullptr), __S(2520), __S(2519), static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Rectangle(0, 0, 14, 10), false, 32));
    this->_firstPerson->DisableRotating();
    this->_secondPerson->DisableRotating();
    (this->_firstPerson->get_Animator()->SpeedMultiplier = 2.0f);
    (this->_secondPerson->get_Animator()->SpeedMultiplier = 2.0f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_firstPerson));
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_secondPerson));
    (this->_startPosition0 = this->_firstPerson->EntityPosition->get_Position());
    (this->_startPosition1 = this->_secondPerson->EntityPosition->get_Position());
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateIdle = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1980, __t1, [__t1]() -> void { __t1->UpdateIdle(); }); }()));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMove = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_0(); (__t2->Init = ([&]() { auto __t3 = this; return ::System::Delegate<void()>::Method((intptr_t)1981, __t3, [__t3]() -> void { __t3->InitMove(); }); }())); return __t2; }());
    stateMove->Trigger->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTrigger*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiTriggerCountdown>())->__ctor(500, ([&]() { auto __t4 = this; return ::System::Delegate<void(double)>::Method((intptr_t)1982, __t4, [__t4](double __a0) -> void { __t4->MoveTick(__a0); }); }()), ([&]() { auto __t5 = this; return ::System::Delegate<void()>::Method((intptr_t)1983, __t5, [__t5]() -> void { __t5->MoveEnd(); }); }()), true)));
    ::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState* stateMoved = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AI::AiState>())->__ctor_UpdateFunction(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)1984, __t6, [__t6]() -> void { __t6->UpdateJumping(); }); }()));
    (this->_aiComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AiComponent>())->__ctor());
    this->_aiComponent->States->Add(__S(96), stateIdle);
    this->_aiComponent->States->Add(__S(833), stateMove);
    this->_aiComponent->States->Add(__S(1476), stateMoved);
    this->_aiComponent->ChangeState(__S(96), false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::AiComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_aiComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t7 = this; return ::System::Delegate<void()>::Method((intptr_t)1985, __t7, [__t7]() -> void { __t7->Update(); }); }()))));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_firstPerson), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjSpriteShadow>())->__ctor_Map_GameObject_i_s(map, static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_secondPerson), ::ProjectZ::InGame::Things::Values::LayerPlayer, __S(924));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::Update() -> void {
    if (((!this->_musicPlaying) && this->get__playerInField()))
    {
        ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(13, 2, 350.0f);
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::InitMove() -> void {
    (this->_moveDirection0 = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_firstPerson->EntityPosition->get_Position()));
    (this->_moveDirection1 = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_secondPerson->EntityPosition->get_Position()));
    if ((this->_moveDirection0 != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->_moveDirection0).Normalize();
    }
    if ((this->_moveDirection1 != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->_moveDirection1).Normalize();
    }
    (this->_moveDistance0 = (14.0f / (1.0f - (::System::MathF::Abs((this->_moveDirection0).X) / 1.85f))));
    (this->_moveDistance1 = (14.0f / (1.0f - (::System::MathF::Abs((this->_moveDirection1).X) / 1.85f))));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::MoveTick(double counter) -> void {
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_centerPosition);
    float playerDistance = (playerDirection).Length();
    if ((playerDistance > 30.0f))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    float moveAmount = (1.0f - static_cast<float>((counter / 500.0)));
    ::Microsoft::Xna::Framework::Vector2 person0Position = (this->_startPosition0 + ((this->_moveDirection0 * this->_moveDistance0) * moveAmount));
    ::Microsoft::Xna::Framework::Vector2 person1Position = (this->_startPosition1 + ((this->_moveDirection1 * this->_moveDistance1) * moveAmount));
    this->_firstPerson->EntityPosition->Set_Vector2(person0Position);
    this->_secondPerson->EntityPosition->Set_Vector2(person1Position);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::MoveEnd() -> void {
    this->MoveTick(1.0);
    this->_aiComponent->ChangeState(__S(1476), false);
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2519));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::UpdateIdle() -> void {
    this->UpdateJumping();
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_centerPosition);
    float playerDistance = (playerDirection).Length();
    if (((playerDistance < 60.0f) && this->get__playerInField()))
    {
        if ((playerDistance > 30.0f))
        {
            this->_aiComponent->ChangeState(__S(833), false);
            ::System::String* direction = (((playerDirection).Y < 0.0f) ? __S(73) : __S(464));
            this->_firstPerson->get_Animator()->Play_s(::System::String::Concat(__S(1132), direction));
            this->_secondPerson->get_Animator()->Play_s(::System::String::Concat(__S(1132), direction));
        }
        else
        {
            this->MoveEnd();
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::UpdateJumping() -> void {
    if (this->_firstPerson->get_Body()->IsGrounded)
    {
        (this->_npcGroundCount -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_npcGroundCount < 0.0f))
        {
            ((this->_firstPerson->get_Body()->Velocity).Z = 1.0f);
            ((this->_secondPerson->get_Body()->Velocity).Z = 1.0f);
            (this->_npcGroundCount = 200.0f);
        }
    }
    ::Microsoft::Xna::Framework::Vector2 playerDirection = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position() - this->_firstPerson->EntityPosition->get_Position());
    float playerDistance = (playerDirection).Length();
    if ((playerDistance < 64.0f))
    {
        ::System::String* direction = (((playerDirection).Y < 0.0f) ? __S(73) : __S(464));
        this->_firstPerson->get_Animator()->Play_s(::System::String::Concat(__S(1132), direction));
        this->_secondPerson->get_Animator()->Play_s(::System::String::Concat(__S(1132), direction));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjBallChildrenAttacked::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjDancingFish.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDancingFish::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 position) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjDancingFish* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((position).X, (position).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-12, -14, 24, 18));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(2582), false));
    this->_animator->Play_s(__S(96));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite* sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition);
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -8, -8, 16, 8, 8); (__t1->IgnoresZ = true); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, sprite, ::ProjectZ::InGame::Things::Values::LayerBottom)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjDancingFish::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

// ---- ObjFishermanBoat.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::__ctor(::ProjectZ::InGame::Map::Map* map, ::ProjectZ::InGame::GameObjects::Things::ObjBoat* parent, int32_t posX, int32_t posY, ::System::String* spawnCondition, ::System::String* animationId, ::System::String* dialogId, ::Microsoft::Xna::Framework::Rectangle bodyRectangle) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat* {
    this->_directionMode = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->SprEditorImage = ::ProjectZ::InGame::Graphics::Resources::SprNpCs);
    (this->EditorIconSource = ::Microsoft::Xna::Framework::Rectangle(276, 2, 15, 16));
    (this->_parent = parent);
    if (::System::String::IsNullOrEmpty(animationId))
    {
        (this->IsDead = true);
        return this;
    }
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 16)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(((bodyRectangle).X - ((bodyRectangle).Width / 2)), ((bodyRectangle).Y - (bodyRectangle).Height), (bodyRectangle).Width, (bodyRectangle).Height));
    (this->_spawnCondition = spawnCondition);
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(::System::String::Concat(__S(2594), animationId), false));
    if ((static_cast<::System::Object*>(this->_animator) == static_cast<::System::Object*>(nullptr)))
    {
        (this->IsDead = true);
        return this;
    }
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero());
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, ((bodyRectangle).X - ((bodyRectangle).Width / 2)), ((bodyRectangle).Y - (bodyRectangle).Height), (bodyRectangle).Width, (bodyRectangle).Height, (bodyRectangle).Height); (__t1->Gravity = -0.15f); return __t1; }()));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2109, __t2, [__t2]() -> void { __t2->OnKeyChange(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_interactionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor(this->_body->BodyBox, ([&]() { auto __t5 = this; return ::System::Delegate<bool()>::Method((intptr_t)2110, __t5, [__t5]() -> bool { return __t5->Interact(); }); }())))); this->AddComponent(__t3, __t4); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t6 = this; return ::System::Delegate<void()>::Method((intptr_t)2111, __t6, [__t6]() -> void { __t6->Update(); }); }()))));
    ([&]() { auto __t7 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t8 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_drawComponent = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerBottom); (__t9->WaterOutline = false); return __t9; }()))); this->AddComponent(__t7, __t8); }());
    ([&]() { auto __t10 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t11 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t10, __t11); }());
    if ((::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2603)), __S(73)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2604)), static_cast<::System::String*>(nullptr))))
    {
        (this->_photoMouse = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse>())->__ctor_Map_i_i_s_s(map, (posX - 17), (posY + 40), static_cast<::System::String*>(nullptr), __S(2605)));
        map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_photoMouse));
        this->_photoMouse->DisableInteractions();
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::SetActive(bool isActive) -> void {
    (this->_interactionComponent->IsActive = isActive);
    (this->_drawComponent->IsActive = isActive);
    (this->_shadowComponent->IsActive = isActive);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::Update() -> void {
    if (this->_directionMode)
    {
        ::Microsoft::Xna::Framework::Vector2 playerDistance = ::Microsoft::Xna::Framework::Vector2((::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_X() - this->EntityPosition->get_X()), (::ProjectZ::InGame::Map::MapManager::ObjLink->EntityPosition->get_Y() - (this->EntityPosition->get_Y() - 4.0f)));
        int32_t dir = 3;
        if (((playerDistance).Length() < 32.0f))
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
    if ((!::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)) && (!this->_animator->IsPlaying)))
    {
        (this->_currentAnimation = static_cast<::System::String*>(nullptr));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_dialogId, __S(2606)), __S(73));
    }
    if (((this->_pullMouse && (static_cast<::System::Object*>(this->_photoMouse) != static_cast<::System::Object*>(nullptr))) && (!this->_falling)))
    {
        ::Microsoft::Xna::Framework::Vector2 targetPosition = ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 25.0f), (this->EntityPosition->get_Y() - 1.0f));
        ::Microsoft::Xna::Framework::Vector2 pullDirection = (targetPosition - this->_photoMouse->EntityPosition->get_Position());
        float pullSpeed = (((this->_photoMouse->get_Body()->CurrentFieldState & ::ProjectZ::InGame::Map::MapStates_FieldStates::DeepWater) != static_cast<::ProjectZ::InGame::Map::MapStates_FieldStates>(0)) ? 0.25f : 0.5f);
        if (((pullDirection).Length() > (pullSpeed * ::ProjectZ::Game1::TimeMultiplier)))
        {
            (pullDirection).Normalize();
            (this->_photoMouse->get_Body()->VelocityTarget = (pullDirection * pullSpeed));
        }
        else
        {
            if ((!this->_pulledMouse))
            {
                (this->_pulledMouse = true);
                ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2607), __S(73));
            }
            (this->_photoMouse->get_Body()->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
            this->_photoMouse->EntityPosition->Set_Vector2(targetPosition);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::DisableRotating() -> void {
    (this->_directionMode = false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::Interact() -> bool {
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::SetVisibility(bool visible) -> void {
    (this->_sprite->IsVisible = visible);
    (this->_shadowComponent->IsActive = visible);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::OnKeyChange() -> void {
    if (!::System::String::op_Equality(this->_spawnCondition, static_cast<::System::String*>(nullptr)))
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
    ::System::String* pullMouseString = __S(2609);
    ::System::String* pullMouseValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(pullMouseString);
    if ((!::System::String::IsNullOrEmpty(pullMouseValue)))
    {
        (this->_pullMouse = true);
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(pullMouseString);
    }
    ::System::String* fallString = __S(2610);
    ::System::String* fallValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(fallString);
    if ((!::System::String::IsNullOrEmpty(fallValue)))
    {
        (this->_falling = true);
        (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3(-1.75f, -0.75f, 0.0f));
        if ((static_cast<::System::Object*>(this->_photoMouse) != static_cast<::System::Object*>(nullptr)))
        {
            (this->_photoMouse->get_Body()->IgnoresZ = false);
            ((this->_photoMouse->get_Body()->Velocity).X = -0.25f);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(fallString);
    }
    ::System::String* resetString = __S(2611);
    ::System::String* resetValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(resetString);
    if ((!::System::String::IsNullOrEmpty(resetValue)))
    {
        (this->_pullMouse = false);
        this->EntityPosition->Set_Vector2(::Microsoft::Xna::Framework::Vector2((this->_parent->EntityPosition->get_X() - 11.0f), (this->_parent->EntityPosition->get_Y() - 16.5f)));
        if ((static_cast<::System::Object*>(this->_photoMouse) != static_cast<::System::Object*>(nullptr)))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_photoMouse));
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(resetString);
    }
    ::System::String* tradeName = __S(2612);
    ::System::String* tradeValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(tradeName);
    if ((!::System::String::IsNullOrEmpty(tradeValue)))
    {
        if (::System::String::op_Equality(tradeValue, __S(7)))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = true);
        }
        if (::System::String::op_Equality(tradeValue, __S(73)))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = false);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(tradeName);
    }
    ::System::String* photoString = __S(2613);
    ::System::String* photoValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(photoString);
    if ((!::System::String::IsNullOrEmpty(photoValue)))
    {
        if (::System::String::op_Equality(photoValue, __S(7)))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = true);
        }
        if (::System::String::op_Equality(photoValue, __S(73)))
        {
            (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = false);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(photoString);
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjFishermanBoat::get_Animator() -> ::ProjectZ::InGame::GameObjects::Base::Animator* {
    return this->_animator;
}

// ---- ObjPhotoMouse.cs
auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::__ctor_0() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse* {
    this->_isActive = true;
    this->_swimDirection = -1;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(2757));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::__ctor_Map_i_i_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* spawnCondition, ::System::String* dialogId) -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse* {
    this->_isActive = true;
    this->_swimDirection = -1;
    this->_nextMoveStep = ::System::gc_new<::System::Collections::Generic::Queue<::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep>>();
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 15)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -15, 16, 16));
    (this->_spawnCondition = spawnCondition);
    (this->_dialogId = dialogId);
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(245), false));
    this->_animator->Play_s(__S(246));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    ::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent* animationComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2(0.0f, 1.0f));
    (this->_body = ([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>())->__ctor(this->EntityPosition, -7, -12, 14, 12, 8); (__t1->FieldRectangle = ::ProjectZ::Base::RectangleF::op_Implicit(map->GetField_i_i(posX, posY))); (__t1->FieldLocked = false); return __t1; }()));
    if (map->Is2dMap)
    {
        (this->_body->IgnoresZ = true);
        (this->_spawnPosition = this->EntityPosition->get_Position());
        (this->_swimMode = true);
        this->_animator->Play_s(::System::String::Concat(__S(2705), ::System::ToStr(this->_swimDirection)));
        this->_body->set_OffsetX(-5.0f);
        this->_body->set_Width(10.0f);
        (this->_body->DragAir = 0.95f);
    }
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)2230, __t2, [__t2]() -> void { __t2->KeyChanged(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(this->_body));
    ([&]() { auto __t3 = ::ProjectZ::InGame::GameObjects::Base::Components::CollisionComponent::Index; auto __t4 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_collisionComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyCollisionComponent>())->__ctor(this->_body, static_cast<::ProjectZ::InGame::Things::Values_CollisionTypes>(278529)))); this->AddComponent(__t3, __t4); }());
    ([&]() { auto __t5 = ::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent::Index; auto __t6 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_interactComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::InteractComponent>())->__ctor((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, -7.0f, -7.0f, 2.0f, 2.0f, 8.0f), ([&]() { auto __t7 = this; return ::System::Delegate<bool()>::Method((intptr_t)2231, __t7, [__t7]() -> bool { return __t7->Interact(); }); }())))); this->AddComponent(__t5, __t6); }());
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(animationComponent));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t8 = this; return ::System::Delegate<void()>::Method((intptr_t)2232, __t8, [__t8]() -> void { __t8->Update(); }); }()))));
    ([&]() { auto __t9 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index; auto __t10 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawComponent>())->__ctor_BodyComponent_CSprite_i(this->_body, this->_sprite, ::ProjectZ::InGame::Things::Values::LayerPlayer); (__t11->WaterOutline = false); return __t11; }())); this->AddComponent(__t9, __t10); }());
    ([&]() { auto __t12 = ::ProjectZ::InGame::GameObjects::Base::Components::DrawShadowComponent::Index; auto __t13 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_shadowComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::BodyDrawShadowComponent>())->__ctor(this->_body, this->_sprite))); this->AddComponent(__t12, __t13); }());
    if ((!::System::String::IsNullOrEmpty(spawnCondition)))
    {
        this->SetActive(false);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SetActive(bool active) -> void {
    (this->_isActive = active);
    (this->_collisionComponent->IsActive = active);
    (this->_sprite->IsVisible = active);
    (this->_shadowComponent->IsActive = active);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::Update() -> void {
    this->UpdateMoving();
    this->UpdateFade();
    this->UpdateSwimming();
    if ((!::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)) && (!this->_animator->IsPlaying)))
    {
        (this->_currentAnimation = static_cast<::System::String*>(nullptr));
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_dialogId, __S(2606)), __S(73));
    }
    if ((((!this->_movingToPlayer) && this->_photoMode) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction == 3)))
    {
        ::System::String* positioned = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2758));
        if (((!::System::String::IsNullOrEmpty(positioned)) && ::System::String::op_Equality(positioned, __S(73))))
        {
            (this->_movingToPlayer = true);
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep { auto __t1 = ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep{}; (__t1.MoveSpeed = 1.0f); (__t1.Offset = ::Microsoft::Xna::Framework::Vector2((80.0f - this->EntityPosition->get_X()), 0.0f)); return __t1; }()));
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep { auto __t2 = ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep{}; (__t2.MoveSpeed = 1.0f); (__t2.Offset = ::Microsoft::Xna::Framework::Vector2(0.0f, (54.0f - this->EntityPosition->get_Y()))); return __t2; }()));
            this->StartMoving();
            ::ProjectZ::Game1::GameManager->StartDialogPath(__S(2759));
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::UpdateSwimming() -> void {
    if (((!this->_swimMode) || this->_isPulled))
    {
        return;
    }
    (this->_swimCounter -= static_cast<double>(::ProjectZ::Game1::DeltaTime));
    if ((this->_swimCounter < static_cast<double>((::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SwimTime - 450))))
    {
        ::System::String* catchMode = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(2760), __S(7));
        if (((this->EntityPosition->get_X() < ((this->_spawnPosition).X - 8.0f)) && ::System::String::op_Equality(catchMode, __S(73))))
        {
            (this->_body->Velocity = ::Microsoft::Xna::Framework::Vector3::get_Zero());
            (this->_isPulled = true);
            this->_animator->Play_s(__S(971));
            ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(2761), __S(73));
        }
    }
    if ((this->_swimCounter < 0.0))
    {
        (this->_swimCounter += static_cast<double>(::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SwimTime));
        if ((((this->_swimDirection > 0) && (((this->_spawnPosition).X + 8.0f) < this->EntityPosition->get_X())) || ((this->_swimDirection < 0) && (this->EntityPosition->get_X() < ((this->_spawnPosition).X - 8.0f)))))
        {
            (this->_swimDirection = (-this->_swimDirection));
            this->_animator->Play_s(::System::String::Concat(__S(2705), ::System::ToStr(this->_swimDirection)));
        }
        ((this->_body->Velocity).X = static_cast<float>(this->_swimDirection));
    }
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::UpdateMoving() -> void {
    if ((!this->_isMoving))
    {
        return;
    }
    ::Microsoft::Xna::Framework::Vector2 targetDistance = (this->_targetPosition - this->EntityPosition->get_Position());
    if (((targetDistance).Length() > (this->_moveSpeed * ::ProjectZ::Game1::TimeMultiplier)))
    {
        (targetDistance).Normalize();
        (this->_body->VelocityTarget = (targetDistance * this->_moveSpeed));
        if ((::System::String::op_Equality(this->_currentAnimation, static_cast<::System::String*>(nullptr)) && (!this->_isPulled)))
        {
            int32_t dir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(targetDistance, 3.926991f);
            this->_animator->Play_s(::System::String::Concat(__S(1044), ::System::ToStr(dir)));
        }
    }
    else
    {
        (this->_body->VelocityTarget = ::Microsoft::Xna::Framework::Vector2::get_Zero());
        this->EntityPosition->Set_Vector2(this->_targetPosition);
        this->_animator->Pause();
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::DequeueMove() -> void {
    ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep move = this->_nextMoveStep->Dequeue();
    (this->_moveSpeed = (move).MoveSpeed);
    (this->_targetPosition = (this->EntityPosition->get_Position() + (move).Offset));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::UpdateFade() -> void {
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::Interact() -> bool {
    if (((!this->_isActive) || ((!this->_blockedExit) && (::ProjectZ::InGame::Map::MapManager::ObjLink->Direction != 2))))
    {
        return false;
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(this->_dialogId);
    return true;
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SetVisibility(bool visible) -> void {
    (this->_sprite->IsVisible = visible);
    (this->_shadowComponent->IsActive = visible);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::KeyChanged() -> void {
    ::System::String* photoMode = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2762));
    if ((!::System::String::IsNullOrEmpty(photoMode)))
    {
        (this->_photoMode = ::System::String::op_Equality(photoMode, __S(73)));
        (this->_blockedExit = true);
        (this->_interactComponent->BoxInteractable = this->_body->BodyBox);
    }
    ::System::String* photoFlash = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(2763));
    if (!::System::String::op_Equality(photoFlash, static_cast<::System::String*>(nullptr)))
    {
        this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjPhotoFlash>())->__ctor(this->Map)));
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(2763));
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
            this->_nextMoveStep->Enqueue(([&]() -> ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep { auto __t1 = ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse_MoveStep{}; (__t1.MoveSpeed = moveSpeed); (__t1.Offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY))); return __t1; }()));
            this->StartMoving();
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(moveString);
    }
    if ((!::System::String::IsNullOrEmpty(this->_spawnCondition)))
    {
        ::System::String* spawnValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_spawnCondition);
        if (((!::System::String::IsNullOrEmpty(spawnValue)) && ::System::String::op_Equality(spawnValue, __S(73))))
        {
            this->SetActive(true);
            ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(spawnValue);
        }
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

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::StartMoving() -> void {
    if (this->_isMoving)
    {
        return;
    }
    (this->_isMoving = true);
    this->DequeueMove();
    this->SetMovingString(true);
    (this->_body->CollisionTypes = ::ProjectZ::InGame::Things::Values_CollisionTypes::None);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::SetMovingString(bool state) -> void {
    ::ProjectZ::Game1::GameManager->SaveManager->SetString(::System::String::Concat(this->_dialogId, __S(221)), (state ? __S(73) : __S(7)));
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::DisableInteractions() -> void {
    (this->_interactComponent->IsActive = false);
    (this->_collisionComponent->IsActive = false);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::PlayAnimation(::System::String* animationName) -> void {
    this->_animator->Play_s(animationName);
}

auto ::ProjectZ::InGame::GameObjects::NPCs::ObjPhotoMouse::get_Body() -> ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* {
    return this->_body;
}

// ---- ObjCameraFieldBoss.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1448));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Red() * 1.0f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss::__ctor_Map_i_i_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey) -> ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, 16, 16));
    (this->_bossKey = strKey);
    (this->_fieldRectangle = map->GetField_i_i(posX, posY));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1476, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->Map->Objects->RegisterAlwaysAnimateObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss::Update() -> void {
    if ((!this->_firstLoop))
    {
        if (((!::System::String::IsNullOrEmpty(this->_bossKey)) && ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_bossKey), __S(73))))
        {
            this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
            return;
        }
        (this->_firstLoop = true);
    }
    if (((::ProjectZ::InGame::Map::Camera::get_ClassicMode() || (::ProjectZ::InGame::Things::GameSettings::CameraMode != 2)) || (!::ProjectZ::InGame::Things::GameSettings::ClassicBosses)))
    {
        return;
    }
    if ((this->_initialized && ::ProjectZ::InGame::Map::MapManager::ObjLink->TransitioningOut))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->QueueClassicReset(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    ::System::String* bossKeyValue = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(this->_bossKey, __S(7));
    if (::System::String::op_Equality(bossKeyValue, __S(73)))
    {
        ::ProjectZ::InGame::Map::MapManager::Camera->QueueClassicReset(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
        return;
    }
    if (((::System::String::op_Equality(bossKeyValue, __S(7)) && (!this->_initialized)) && this->get__playerInField()))
    {
        (this->_initialized = true);
        ::ProjectZ::InGame::Map::MapManager::Camera->ForceClassicCamera(true);
    }
    else
    {
        if ((this->_initialized && (!this->get__playerInField())))
        {
            (this->_initialized = false);
            ::ProjectZ::InGame::Map::MapManager::Camera->ForceClassicCamera(false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCameraFieldBoss::get__playerInField() -> bool {
    return (this->_fieldRectangle).Contains(::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition());
}

// ---- ObjCockParticle.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::__ctor(::ProjectZ::InGame::Map::Map* map, ::Microsoft::Xna::Framework::Vector2 endPosition) -> ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle* {
    this->_sprites = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite*>::New(4);
    this->_positions = ::System::Array<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>::New(4);
    this->_color0 = ::Microsoft::Xna::Framework::Color(57, 0, 189);
    this->_color1 = ::Microsoft::Xna::Framework::Color(255, 181, 49);
    this->_circleCenters = ::System::Array<::Microsoft::Xna::Framework::Vector2>::New(7);
    this->_circleRadians = ::System::Array<float>::New(7);
    this->_isRunning = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->Tags = ::ProjectZ::InGame::Things::Values_GameObjectTag::Enemy);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f((endPosition).X, (endPosition).Y, 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_circleRadians->at(0) = 3.2986722f);
    (this->_circleRadians->at(1) = 3.2986722f);
    (this->_circleRadians->at(2) = 5.340708f);
    (this->_circleRadians->at(3) = 3.4557521f);
    (this->_circleRadians->at(4) = 2.8274333f);
    (this->_circleRadians->at(5) = 4.55531f);
    (this->_circleRadians->at(6) = 1.5707964f);
    ::Microsoft::Xna::Framework::Vector2 startOffset = ::Microsoft::Xna::Framework::Vector2(-10.0f, -12.0f);
    (this->_circleCenters->at((this->_circleCenters->get_Length() - 1)) = (endPosition + startOffset));
    float radiantSum = 3.1415927f;
    {
        int32_t i = (this->_circleCenters->get_Length() - 2);
        for (; (i >= 0); (i--))
        {
            float radiant = (radiantSum - this->_circleRadians->at((i + 1)));
            if (((i % 2) == 1))
            {
                (radiant = (radiantSum + this->_circleRadians->at((i + 1))));
            }
            if (((i % 2) == 1))
            {
                (radiantSum += (this->_circleRadians->at((i + 1)) + 3.1415927f));
            }
            else
            {
                (radiantSum -= (this->_circleRadians->at((i + 1)) + 3.1415927f));
            }
            ::Microsoft::Xna::Framework::Vector2 offset = ((::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(radiant)), ::System::MathF::Sin(radiant)) * 10.0f) * 2.0f);
            (this->_circleCenters->at(i) = (this->_circleCenters->at((i + 1)) + offset));
        }
    }
    (this->_startRadiants = 3.1415927f);
    {
        int32_t i = 0;
        for (; (i < this->_circleRadians->get_Length()); (i++))
        {
            if (((i % 2) == 1))
            {
                (this->_startRadiants -= this->_circleRadians->at(i));
            }
            else
            {
                (this->_startRadiants += this->_circleRadians->at(i));
            }
        }
    }
    if (((this->_circleRadians->get_Length() % 2) == 0))
    {
        (this->_startRadiants += 3.1415927f);
    }
    (this->_sprites->at(0) = ([&]() { auto __t1 = __S(1491); auto __t2 = (this->_positions->at(0) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f)); auto __t3 = ::Microsoft::Xna::Framework::Vector2(-4.0f, -4.0f); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__t1, __t2, __t3); }()));
    (this->_sprites->at(1) = ([&]() { auto __t4 = __S(1492); auto __t5 = (this->_positions->at(1) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f)); auto __t6 = ::Microsoft::Xna::Framework::Vector2(-3.0f, -3.0f); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__t4, __t5, __t6); }()));
    (this->_sprites->at(2) = ([&]() { auto __t7 = __S(1493); auto __t8 = (this->_positions->at(2) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f)); auto __t9 = ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__t7, __t8, __t9); }()));
    (this->_sprites->at(3) = ([&]() { auto __t10 = __S(1493); auto __t11 = (this->_positions->at(3) = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(0.0f, 0.0f, 0.0f)); auto __t12 = ::Microsoft::Xna::Framework::Vector2(-2.0f, -2.0f); return (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_s_CPosition_Vector2(__t10, __t11, __t12); }()));
    (this->_endPosition = endPosition);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* damageCollider = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -3.0f, -3.0f, 0.0f, 6.0f, 6.0f, 8.0f, false);
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* hittableBox = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f_f_b(this->EntityPosition, -4.0f, -4.0f, 0.0f, 8.0f, 8.0f, 8.0f, false);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t13 = this; return ::System::Delegate<void()>::Method((intptr_t)1494, __t13, [__t13]() -> void { __t13->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t14 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1495, __t14, [__t14](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t14->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerTop, this->EntityPosition)));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::LightDrawComponent>())->__ctor_DrawTemplate(([&]() { auto __t15 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1496, __t15, [__t15](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t15->DrawLight(__a0); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::Update() -> void {
    (this->_moveCounter += ::ProjectZ::Game1::DeltaTime);
    ::Microsoft::Xna::Framework::Vector2 position0 = this->GetPosition(this->_moveCounter);
    this->_positions->at(0)->Set_Vector2(position0);
    ::Microsoft::Xna::Framework::Vector2 position1 = this->GetPosition((this->_moveCounter - 100.0f));
    this->_positions->at(1)->Set_Vector2(position1);
    ::Microsoft::Xna::Framework::Vector2 position2 = this->GetPosition((this->_moveCounter - 200.0f));
    this->_positions->at(2)->Set_Vector2(position2);
    ::Microsoft::Xna::Framework::Vector2 position3 = this->GetPosition((this->_moveCounter - 300.0f));
    this->_positions->at(3)->Set_Vector2(position3);
    if ((position0 == ::Microsoft::Xna::Framework::Vector2::get_Zero()))
    {
        (this->_isRunning = false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::GetPosition(float time_) -> ::Microsoft::Xna::Framework::Vector2 {
    float circleTime = (time_ * 0.003926991f);
    float radiantSum = this->_startRadiants;
    {
        int32_t i = 0;
        for (; (i < this->_circleRadians->get_Length()); (i++))
        {
            if ((circleTime < this->_circleRadians->at(i)))
            {
                float radiant = (radiantSum + circleTime);
                if (((i % 2) != 1))
                {
                    (radiant = (radiantSum - circleTime));
                }
                return (this->_circleCenters->at(i) + (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(radiant)), ::System::MathF::Sin(radiant)) * 10.0f));
            }
            else
            {
                (circleTime -= this->_circleRadians->at(i));
                if (((i % 2) == 1))
                {
                    (radiantSum += (this->_circleRadians->at(i) + 3.1415927f));
                }
                else
                {
                    (radiantSum -= (this->_circleRadians->at(i) + 3.1415927f));
                }
            }
        }
    }
    ::Microsoft::Xna::Framework::Vector2 startPosition = (this->_circleCenters->at((this->_circleCenters->get_Length() - 1)) - (::Microsoft::Xna::Framework::Vector2((-::System::MathF::Cos(radiantSum)), ::System::MathF::Sin(radiantSum)) * 10.0f));
    ::Microsoft::Xna::Framework::Vector2 targetPosition = this->_endPosition;
    float percentage = (((circleTime / 0.003926991f) / 1000.0f) * 5.0f);
    ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2::Lerp(startPosition, targetPosition, percentage);
    if ((percentage < 1.0f))
    {
        return newPosition;
    }
    else
    {
        return ::Microsoft::Xna::Framework::Vector2::get_Zero();
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    ::Microsoft::Xna::Framework::Color color = ((::System::fmod_(::ProjectZ::Game1::TotalGameTime, 132.0) < 66.0) ? this->_color0 : this->_color1);
    if (::ProjectZ::InGame::Things::GameSettings::EpilepsySafe)
    {
        (color = this->_color1);
    }
    {
        int32_t i = 0;
        for (; (i < this->_sprites->get_Length()); (i++))
        {
            if ((this->_positions->at(i)->get_Position() != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                (this->_sprites->at(i)->Color = color);
                this->_sprites->at(i)->Draw(spriteBatch);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::DrawLight(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!::ProjectZ::InGame::Things::GameSettings::ObjectLights))
    {
        return;
    }
    {
        int32_t i = 0;
        for (; (i < this->_sprites->get_Length()); (i++))
        {
            if ((this->_positions->at(i)->get_Position() != ::Microsoft::Xna::Framework::Vector2::get_Zero()))
            {
                float sizeMult = ((i == 0) ? 1.0f : 0.75f);
                ::ProjectZ::InGame::Graphics::DrawHelper::DrawLight(spriteBatch, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((this->_positions->at(i)->get_X() - (16.0f * sizeMult))), static_cast<int32_t>((this->_positions->at(i)->get_Y() - (16.0f * sizeMult))), static_cast<int32_t>((32.0f * sizeMult)), static_cast<int32_t>((32.0f * sizeMult))), ::Microsoft::Xna::Framework::Color::get_White());
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjCockParticle::IsRunning() -> bool {
    return this->_isRunning;
}

// ---- ObjItemDisabler.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1564));
    (this->EditorColor = ::Microsoft::Xna::Framework::Color::get_Red());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1558, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjItemDisabler::Update() -> void {
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableItems = true);
}

// ---- ObjJump.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjJump::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjJump* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1565));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Pink() * 0.5f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjJump::__ctor_Map_i_i_i_i_i_i_f_f_i_b_b(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, int32_t fieldWidth, int32_t fieldHeight, float height, float speed, int32_t inertiaTime, bool ignoreCollision, bool moveOnTop) -> ::ProjectZ::InGame::GameObjects::Things::ObjJump* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>(posX), static_cast<float>(posY), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(0, 0, fieldWidth, fieldHeight));
    (this->_offset = ::Microsoft::Xna::Framework::Vector2(static_cast<float>(offsetX), static_cast<float>(offsetY)));
    (this->_height = height);
    (this->_speed = speed);
    (this->_inertiaTime = static_cast<float>(inertiaTime));
    (this->_ignoreCollision = ignoreCollision);
    (this->_moveOnTop = moveOnTop);
    (this->_direction = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(this->_offset, 3.926991f));
    ::ProjectZ::InGame::GameObjects::Base::CObjects::CBox* box = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CBox>())->__ctor_CPosition_f_f_f_f_f(this->EntityPosition, 0.0f, 0.0f, static_cast<float>(fieldWidth), static_cast<float>(fieldHeight), 16.0f);
    ([&]() { auto __t1 = ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent::Index; auto __t2 = static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((this->_pushComponent = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent>())->__ctor_CBox_PushableTemplate(box, ([&]() { auto __t3 = this; return ::System::Delegate<bool(::Microsoft::Xna::Framework::Vector2, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType)>::Method((intptr_t)1559, __t3, [__t3](::Microsoft::Xna::Framework::Vector2 __a0, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType __a1) -> bool { return __t3->OnPush(__a0, __a1); }); }())))); this->AddComponent(__t1, __t2); }());
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjJump::OnPush(::Microsoft::Xna::Framework::Vector2 direction, ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType type) -> bool {
    int32_t cliffDir = ::ProjectZ::InGame::GameObjects::Base::AnimationHelper::GetDirection(direction, 3.926991f);
    if (((cliffDir != this->_direction) || (type == ::ProjectZ::InGame::GameObjects::Base::Components::PushableComponent_PushType::Impact)))
    {
        return false;
    }
    if ((!::ProjectZ::InGame::Map::MapManager::ObjLink->IsDashing()))
    {
        ::Microsoft::Xna::Framework::Vector2 vecDirection = ::ProjectZ::InGame::Controls::ControlHandler::GetMoveVector2();
        bool doJump = ([&]() -> bool {  auto __t1 = cliffDir; {  if ((__t1 == 0)) return ((vecDirection).X < -0.85f); } {  if ((__t1 == 1)) return ((vecDirection).Y < -0.85f); } {  if ((__t1 == 2)) return ((vecDirection).X > 0.85f); } {  if ((__t1 == 3)) return ((vecDirection).Y > 0.85f); } {  if (true) return false; } return ::System::switch_fail<bool>(); }());
        if ((!doJump))
        {
            return false;
        }
    }
    if ((this->_pushComponent->LastWaitTime >= ::ProjectZ::Game1::TotalGameTimeLast))
    {
        (this->_pushComponent->InertiaCounter -= ::ProjectZ::Game1::DeltaTime);
        (this->_pushComponent->LastWaitTime = ::ProjectZ::Game1::TotalGameTime);
    }
    else
    {
        (this->_pushComponent->InertiaCounter = this->_inertiaTime);
        (this->_pushComponent->LastWaitTime = ::ProjectZ::Game1::TotalGameTime);
    }
    if (((this->_pushComponent->InertiaCounter > 0.0f) && (!::ProjectZ::InGame::Map::MapManager::ObjLink->IsDashing())))
    {
        return false;
    }
    ::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent* playerBody = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body();
    ::Microsoft::Xna::Framework::Vector2 goalPosition = ::ProjectZ::InGame::Map::MapManager::ObjLink->get_Position();
    if ((cliffDir == 0))
    {
        ((goalPosition).X = ((((this->EntityPosition->get_Position()).X + static_cast<float>((this->EntitySize).Width)) + (this->_offset).X) - (playerBody->get_Width() / 2.0f)));
    }
    else
    {
        if ((cliffDir == 2))
        {
            ((goalPosition).X = (((this->EntityPosition->get_Position()).X + (this->_offset).X) + (playerBody->get_Width() / 2.0f)));
        }
        else
        {
            if ((cliffDir == 1))
            {
                ((goalPosition).Y = (((this->EntityPosition->get_Position()).Y + static_cast<float>((this->EntitySize).Height)) + (this->_offset).Y));
            }
            else
            {
                if ((cliffDir == 3))
                {
                    ((goalPosition).Y = (((this->EntityPosition->get_Position()).Y + (this->_offset).Y) + playerBody->get_Height()));
                }
            }
        }
    }
    if (((cliffDir % 2) != 0))
    {
        ((goalPosition).X += (this->_offset).X);
    }
    if (((cliffDir % 2) == 0))
    {
        ((goalPosition).Y += (this->_offset).Y);
    }
    float goalPositionZ = 0.0f;
    if (((!this->_ignoreCollision) || this->_moveOnTop))
    {
        ::ProjectZ::Base::Box collidingBox = ::ProjectZ::Base::Box::Empty;
        if (this->Map->Objects->Collision_Box_Box_CollisionTypes_i_i_BoxR(::ProjectZ::Base::Box(((goalPosition).X + playerBody->get_OffsetX()), ((goalPosition).Y + playerBody->get_OffsetY()), 0.0f, playerBody->get_Width(), playerBody->get_Height(), 8.0f), ::ProjectZ::Base::Box::Empty, ::ProjectZ::InGame::Things::Values_CollisionTypes::Normal, 0, 0, collidingBox))
        {
            if (((!this->_moveOnTop) || (((collidingBox).Z + (collidingBox).Depth) > 8.0f)))
            {
                return true;
            }
            (goalPositionZ = (collidingBox).get_Top());
        }
    }
    float offsetLength = (this->_offset).Length();
    float jumpMult = 1.0f;
    if ((offsetLength > 16.0f))
    {
        (jumpMult += ((offsetLength - 16.0f) / 32.0f));
    }
    if (((this->_offset).Y < -4.0f))
    {
        (jumpMult *= 0.75f);
    }
    float speedMult = 1.0f;
    if ((offsetLength > 16.0f))
    {
        (speedMult = (1.0f - ((offsetLength - 16.0f) / 80.0f)));
    }
    ::ProjectZ::InGame::Map::MapManager::ObjLink->StartRailJump(goalPosition, (jumpMult * this->_height), (speedMult * this->_speed), goalPositionZ);
    return true;
}

// ---- ObjMusicTile.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile* {
    this->_lastTrackId = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1594));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile* {
    this->_lastTrackId = -1;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1602, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->UpdateMusicData();
    (this->_introMusic = ::System::String::op_Equality(::ProjectZ::Game1::GameManager->SaveManager->GetString_s_s(__S(1597), __S(7)), __S(73)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::GetCurrentMusicTileTrack() -> ::System::String* {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    int32_t linkPosX = (static_cast<int32_t>((Link->get_PosX() - static_cast<float>((this->Map->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize)))) / 16);
    int32_t linkPosY = (static_cast<int32_t>(((Link->get_PosY() - 4.0f) - static_cast<float>((this->Map->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize)))) / 16);
    ::Microsoft::Xna::Framework::Point position = ::Microsoft::Xna::Framework::Point(linkPosX, linkPosY);
    bool posCheckX = ((0 <= (position).X) && ((position).X < this->_musicData->GetLength(0)));
    bool posCheckY = ((0 <= (position).Y) && ((position).Y < this->_musicData->GetLength(1)));
    if (((!posCheckX) || (!posCheckY)))
    {
        return __S(0);
    }
    return this->_musicData->at((position).X, (position).Y);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::Update() -> void {
    ::ProjectZ::InGame::GameObjects::ObjLink* Link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((((static_cast<::System::Object*>(this->_musicData) == static_cast<::System::Object*>(nullptr)) || Link->IsShowingSword()) || Link->IsTransitioning))
    {
        return;
    }
    if ((this->_introMusic && (this->_lastTrackId != 28)))
    {
        (this->_lastTrackId = 28);
        ::ProjectZ::Game1::AudioManager->SetMusic(28, 0, true);
        return;
    }
    else
    {
        if ((!this->_introMusic))
        {
            ::System::String* trackStr = this->GetCurrentMusicTileTrack();
            if (::System::String::op_Equality(trackStr, __S(0)))
            {
                return;
            }
            int32_t trackID{};
            if ((::System::Prim<int32_t>::TryParse(trackStr, trackID) && (trackID != this->_lastTrackId)))
            {
                if (Link->NoFadeObjMusicTile)
                {
                    (Link->NoFadeObjMusicTile = false);
                    ::ProjectZ::Game1::AudioManager->SetMusic(trackID, 0, true);
                }
                else
                {
                    ::ProjectZ::Game1::AudioManager->SetMusicFadeTransition(trackID, 0, 350.0f);
                }
                (this->_lastTrackId = trackID);
            }
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::SwordCollected() -> void {
    (this->_lastTrackId = -1);
    (this->_introMusic = false);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjMusicTile::UpdateMusicData() -> void {
    ::System::String* musicTileData = __S(1600);
    if (::ProjectZ::InGame::Things::GameSettings::ClassicMusic)
    {
        (musicTileData = __S(1601));
    }
    // 3DS port (hand edit): the grid is read-only and the same file every time; parsing it
    // took ~120 ms of every overworld load on the console. Keep one parsed copy per file.
    // The cached grids are pinned (never collected): Array2 derives from Object virtually,
    // so a root slot must hold the Object* (static_cast), not the Array2* address.
    static ::System::Array2<::System::String*>* s_cache[2] = {nullptr, nullptr};
    const int ci = ::ProjectZ::InGame::Things::GameSettings::ClassicMusic ? 1 : 0;
    if (::ProjectZ::Game1::EditorMode)
        s_cache[ci] = nullptr;
    if (s_cache[ci] == nullptr) {
        auto* grid = ::ProjectZ::InGame::SaveLoad::DataMapSerializer::LoadData(::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::PathDataFolder, musicTileData));
        if (grid && !::ProjectZ::Game1::EditorMode) { ::System::gc::pin(static_cast<::System::Object*>(grid)); s_cache[ci] = grid; }
        (this->_musicData = grid);
        return;
    }
    (this->_musicData = s_cache[ci]);
}

// ---- ObjPositionDialog.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1610));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::__ctor_Map_i_i_s_s_s(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, ::System::String* strKey, ::System::String* strValue, ::System::String* dialogName) -> ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_strKey = strKey);
    (this->_strValue = strValue);
    (::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::CurrentMap = map);
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(::System::String::Concat(dialogName, __S(91)), posX);
    ::ProjectZ::Game1::GameManager->SaveManager->SetInt(::System::String::Concat(dialogName, __S(92)), posY);
    (this->_spawnObject = static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjDialogBox>())->__ctor_Map_i_i_s(map, posX, posY, dialogName)));
    this->Map->Objects->SpawnObject_GameObject(this->_spawnObject);
    this->_spawnObject->set_IsActive(false);
    if ((!::System::String::IsNullOrEmpty(this->_strKey)))
    {
        this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::KeyChangeListenerComponent>())->__ctor_KeyChangeTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1621, __t1, [__t1]() -> void { __t1->KeyChanged(); }); }()))));
        this->KeyChanged();
    }
    else
    {
        this->_spawnObject->set_IsActive(true);
        (this->IsDead = true);
    }
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjPositionDialog::KeyChanged() -> void {
    ::System::String* value = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(this->_strKey);
    if (((!this->_isSpawned) && ::System::String::op_Equality(value, this->_strValue)))
    {
        this->_spawnObject->set_IsActive(true);
        (this->_isSpawned = true);
        this->Map->Objects->DeleteObjects->Add(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this));
    }
}

// ---- ObjRaccoonTeleporter.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1622));
    (this->EditorColor = (::Microsoft::Xna::Framework::Color::get_Green() * 0.5f));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter::__ctor_Map_i_i_i_i_i_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY, int32_t offsetX, int32_t offsetY, int32_t width, int32_t height, int32_t mode) -> ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter* {
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->_posY = posY);
    (this->_offsetX = offsetX);
    (this->_offsetY = offsetY);
    (this->_mode = mode);
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::ObjectCollisionComponent>())->__ctor_Rectangle_ObjectCollisionTemplate(::Microsoft::Xna::Framework::Rectangle(posX, posY, width, height), ([&]() { auto __t1 = this; return ::System::Delegate<void(::ProjectZ::InGame::GameObjects::Base::GameObject*)>::Method((intptr_t)1636, __t1, [__t1](::ProjectZ::InGame::GameObjects::Base::GameObject* __a0) -> void { __t1->OnCollision(__a0); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t2 = this; return ::System::Delegate<void()>::Method((intptr_t)1637, __t2, [__t2]() -> void { __t2->Update(); }); }()))));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter::Update() -> void {
    if ((!this->_isTeleporting))
    {
        return;
    }
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
    }
    (this->_teleportCount += (::ProjectZ::Game1::DeltaTime * static_cast<float>(this->_direction)));
    if ((this->_teleportCount >= this->_teleportTime))
    {
        (this->_teleportCount = this->_teleportTime);
        (this->_direction = -1);
        float LinkPosX = (::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosX() + static_cast<float>((this->_offsetX * ::ProjectZ::InGame::Things::Values::TileSize)));
        float LinkPosY = ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_PosY() + static_cast<float>((this->_offsetY * ::ProjectZ::InGame::Things::Values::TileSize))) - static_cast<float>(this->_extraYOffset));
        ::Microsoft::Xna::Framework::Vector2 newPosition = ::Microsoft::Xna::Framework::Vector2(LinkPosX, LinkPosY);
        ::ProjectZ::InGame::Map::MapManager::ObjLink->SetPosition(newPosition);
    }
    if (((this->_direction < 0) && (this->_teleportCount <= 0.0f)))
    {
        (this->_isTeleporting = false);
        (this->_teleportCount = 0.0f);
        if (::ProjectZ::InGame::Map::Camera::get_ClassicMode())
        {
            ((::ProjectZ::InGame::Map::MapManager::ObjLink->get_Body()->Velocity).Y += -0.85f);
        }
    }
    if ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()))
    {
        ::ProjectZ::InGame::GameSystems::MapTransitionSystem* transitionSystem = ::System::cast<::ProjectZ::InGame::GameSystems::MapTransitionSystem>(::ProjectZ::Game1::GameManager->GameSystems->get_Item(::System::TypeOf<::ProjectZ::InGame::GameSystems::MapTransitionSystem>()));
        transitionSystem->SetColorMode(((this->_mode == 0) ? ::Microsoft::Xna::Framework::Color::get_White() : ::Microsoft::Xna::Framework::Color::get_Black()), ::Microsoft::Xna::Framework::MathHelper::Clamp((this->_teleportCount / this->_fadeTime), 0.0f, 1.0f), false);
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjRaccoonTeleporter::OnCollision(::ProjectZ::InGame::GameObjects::Base::GameObject* gameObject) -> void {
    if (this->_isTeleporting)
    {
        return;
    }
    int32_t triggerThreshold = (this->_posY + 21);
    if (((!::ProjectZ::InGame::Things::GameSettings::ClassicScrolling) || (!::ProjectZ::InGame::Map::Camera::get_ClassicMode())))
    {
        if (((::ProjectZ::InGame::Map::MapManager::ObjLink->get_CenterPosition()).Y > static_cast<float>(triggerThreshold)))
        {
            return;
        }
    }
    (this->_extraYOffset = (::ProjectZ::InGame::Map::Camera::get_ClassicMode() ? 4 : 0));
    (this->_teleportTime = static_cast<float>((::ProjectZ::InGame::Map::Camera::get_ClassicMode() ? 0 : 300)));
    (this->_fadeTime = static_cast<float>(((this->_mode == 0) ? 200 : 250)));
    (this->_direction = 1);
    (this->_isTeleporting = true);
    if ((this->_mode == 0))
    {
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1623), true, 1.0f, 0.0f, false, 0.0f);
        ::ProjectZ::Game1::GameManager->SaveManager->SetString(__S(1624), __S(7));
    }
}

// ---- ObjSwordSpawner.cs
auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner::__ctor_0() -> ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner* {
    this->_drawThunder = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_s(__S(1650));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner::__ctor_Map_i_i(::ProjectZ::InGame::Map::Map* map, int32_t posX, int32_t posY) -> ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner* {
    this->_drawThunder = true;
    this->::ProjectZ::InGame::GameObjects::Base::GameObject::__ctor_Map(map);
    (this->EntityPosition = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition>())->__ctor_f_f_f(static_cast<float>((posX + 8)), static_cast<float>((posY + 8)), 0.0f));
    (this->EntitySize = ::Microsoft::Xna::Framework::Rectangle(-8, -8, 16, 16));
    (this->_animator = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(1651), false));
    (this->_thunder = ::ProjectZ::InGame::Graphics::Resources::GetSprite(__S(1652)));
    (this->_sprite = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::CObjects::CSprite>())->__ctor_CPosition(this->EntityPosition));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::BaseAnimationComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::AnimationComponent>())->__ctor(this->_animator, this->_sprite, ::Microsoft::Xna::Framework::Vector2::get_Zero())));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::UpdateComponent>())->__ctor_UpdateTemplate(([&]() { auto __t1 = this; return ::System::Delegate<void()>::Method((intptr_t)1679, __t1, [__t1]() -> void { __t1->Update(); }); }()))));
    this->AddComponent(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index, static_cast<::ProjectZ::InGame::GameObjects::Base::Components::Component*>((::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>())->__ctor_DrawTemplate_i_CPosition(([&]() { auto __t2 = this; return ::System::Delegate<void(::Microsoft::Xna::Framework::Graphics::SpriteBatch*)>::Method((intptr_t)1680, __t2, [__t2](::Microsoft::Xna::Framework::Graphics::SpriteBatch* __a0) -> void { __t2->Draw(__a0); }); }()), ::ProjectZ::InGame::Things::Values::LayerBottom, this->EntityPosition)));
    return this;
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner::SpawnSword() -> void {
    (this->_spawnedSword = true);
    (this->_objSword = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Things::ObjItem>())->__ctor_Map_i_i_s_s_s_s_b(this->Map, (static_cast<int32_t>(this->EntityPosition->get_X()) - 8), static_cast<int32_t>(this->EntityPosition->get_Y()), static_cast<::System::String*>(nullptr), __S(407), __S(407), static_cast<::System::String*>(nullptr), false));
    (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->_objSword->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->IsActive = false);
    (this->_swordBody = ::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent>(this->_objSword->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::BodyComponent::Index)));
    this->_swordBody->set_OffsetY(static_cast<float>(this->_swordBody->get_OffsetY() - 1.0f));
    (this->_swordBody->Bounciness2D = 0.5f);
    this->Map->Objects->SpawnObject_GameObject(static_cast<::ProjectZ::InGame::GameObjects::Base::GameObject*>(this->_objSword));
    (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = true);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(true);
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner::Update() -> void {
    (this->_counter += ::ProjectZ::Game1::DeltaTime);
    (this->_animationCounter += ::ProjectZ::Game1::DeltaTime);
    if (((!this->_spawnedSword) || (this->_animationCounter < 10500.0f)))
    {
        ::ProjectZ::InGame::Map::MapManager::ObjLink->FreezePlayer();
        (::ProjectZ::Game1::GameManager->InGameOverlay->DisableInventoryToggle = true);
    }
    if (((this->_animationCounter > 2200.0f) && (!this->_soundEffect)))
    {
        (this->_soundEffect = true);
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1653), true, 1.0f, 0.0f, false, 0.0f);
    }
    if (this->_drawThunder)
    {
        (this->_thunderCounter -= ::ProjectZ::Game1::DeltaTime);
        if ((this->_thunderCounter < 0.0f))
        {
            (this->_thunderCounter += 66.0f);
            ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(1654), true, 1.0f, 0.0f, false, 0.0f);
        }
    }
    if (((this->_animationCounter > 2750.0f) && (!this->_animationStarted)))
    {
        (this->_animationStarted = true);
        this->_animator->Play_s(__S(96));
    }
    if ((this->_drawThunder && (this->_animationCounter > 7250.0f)))
    {
        (this->_drawThunder = false);
        (this->_thunderIndex = -1);
    }
    if ((((this->_animationCounter > 2750.0f) && (!this->_animator->IsPlaying)) && (!this->_spawnedSword)))
    {
        this->SpawnSword();
    }
    (this->_spriteShader = ((::System::fmod_(this->_counter, 132.0f) >= 66.0f) ? ::ProjectZ::InGame::Graphics::Resources::DamageSpriteShader0 : static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr)));
    if ((this->_counter > 132.0f))
    {
        (this->_counter -= 132.0f);
        (this->_thunderIndex += ::ProjectZ::Game1::RandomNumber->Next(1, 4));
        (this->_thunderIndex %= 4);
    }
    if (((static_cast<::System::Object*>(this->_objSword) != static_cast<::System::Object*>(nullptr)) && (!this->_swordHitFloor)))
    {
        if (((this->_swordBody->Velocity).Y < 0.0f))
        {
            (this->_swordHitFloor = true);
            (::System::cast<::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent>(this->_objSword->Components->at(::ProjectZ::InGame::GameObjects::Base::Components::DrawComponent::Index))->IsActive = true);
            (::ProjectZ::InGame::Map::MapManager::ObjLink->DisableDirHack2D = false);
            ::ProjectZ::InGame::Map::MapManager::ObjLink->DisableInventory(false);
        }
    }
}

auto ::ProjectZ::InGame::GameObjects::Things::ObjSwordSpawner::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((static_cast<::System::Object*>(this->_spriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, this->_spriteShader);
    }
    if (((static_cast<::System::Object*>(this->_objSword) != static_cast<::System::Object*>(nullptr)) && (!this->_swordHitFloor)))
    {
        this->_objSword->Draw(spriteBatch);
    }
    if (this->_animator->IsPlaying)
    {
        this->_sprite->Draw(spriteBatch);
    }
    if (this->_drawThunder)
    {
        if ((this->_thunderIndex == 0))
        {
            spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, this->_thunder->Origin, this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
            spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2(this->EntityPosition->get_X(), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3), 0.0f);
        }
        else
        {
            if ((this->_thunderIndex == 1))
            {
                spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 16.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, this->_thunder->Origin, this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2), 0.0f);
                spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 16.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1), 0.0f);
            }
            else
            {
                if ((this->_thunderIndex == 2))
                {
                    spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 16.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, this->_thunder->Origin, this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(3), 0.0f);
                    spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 16.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
                }
                else
                {
                    if ((this->_thunderIndex == 3))
                    {
                        spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() + 32.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, this->_thunder->Origin, this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(1), 0.0f);
                        spriteBatch->Draw(this->_thunder->Texture, ::Microsoft::Xna::Framework::Vector2((this->EntityPosition->get_X() - 32.0f), this->EntityPosition->get_Y()), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_thunder->ScaledRectangle)), ::Microsoft::Xna::Framework::Color::get_White(), 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), this->_thunder->Scale, static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(2), 0.0f);
                    }
                }
            }
        }
    }
    if ((static_cast<::System::Object*>(this->_spriteShader) != static_cast<::System::Object*>(nullptr)))
    {
        spriteBatch->End();
        ::ProjectZ::InGame::Map::ObjectManager::SpriteBatchBegin(spriteBatch, static_cast<::ProjectZ::InGame::Graphics::SpriteShader*>(nullptr));
    }
}

// ---- InterfaceImagePlayer.cs
auto ::InterfaceImagePlayer::__ctor(::ProjectZ::InGame::GameObjects::Base::Animator* player, ::ProjectZ::InGame::GameObjects::Base::Animator* sword, ::Microsoft::Xna::Framework::Graphics::Texture2D* texture, ::Microsoft::Xna::Framework::Rectangle source, ::Microsoft::Xna::Framework::Point size, ::Microsoft::Xna::Framework::Point margin) -> ::InterfaceImagePlayer* {
    this->::ProjectZ::InGame::Interface::InterfaceImage::__ctor_Texture2D_Rectangle_Point_Point(texture, source, size, margin);
    (this->_player = player);
    (this->_sword = sword);
    return this;
}

auto ::InterfaceImagePlayer::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 drawPosition, float scale, float transparency) -> void {
    ::Microsoft::Xna::Framework::Color color = (this->ImageColor * transparency);
    ::Microsoft::Xna::Framework::Vector2 basePos = (drawPosition + (this->Offset * scale));
    spriteBatch->Draw(this->_player->SprTexture, basePos, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_player->get_CurrentFrame()->SourceRectangle)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, this->Effects, 0.0f);
    if ((!this->ShowSword))
    {
        return;
    }
    int32_t gripX = (this->ShowShield ? 8 : 7);
    ::Microsoft::Xna::Framework::Vector2 swordOffset = (basePos + (::Microsoft::Xna::Framework::Vector2(static_cast<float>(((this->_sword->get_CurrentFrame()->Offset).X + gripX)), static_cast<float>(((this->_sword->get_CurrentFrame()->Offset).Y + 13))) * scale));
    spriteBatch->Draw(this->_sword->SprTexture, swordOffset, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(this->_sword->get_CurrentFrame()->SourceRectangle)), color, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), scale, this->Effects, 0.0f);
}

// ---- DiscoveryFog.cs
auto ::ProjectZ::InGame::Map::DiscoveryFog::OnLoad() -> void {
    (this->_builtSourceKey = static_cast<::System::String*>(nullptr));
    ::System::String* modFile = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathLAHDMods(), __S(3115));
    ::ProjectZ::InGame::Things::ModFile::Parse(modFile, static_cast<::System::Object*>(this));
    (this->_fogColor = ::Microsoft::Xna::Framework::Color(this->fog_red, this->fog_grn, this->fog_blu));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::Update() -> void {
    if ((!this->ResolveSource()))
    {
        (this->_freezeActive = false);
        return;
    }
    this->EnsureGrid();
    (this->_freezeActive = true);
    ::ProjectZ::InGame::GameObjects::ObjLink* link = ::ProjectZ::InGame::Map::MapManager::ObjLink;
    if ((static_cast<::System::Object*>(([&]() -> ::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition* { auto __t1 = link; return __t1 != nullptr ? (::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*)__t1->EntityPosition : static_cast<::ProjectZ::InGame::GameObjects::Base::CObjects::CPosition*>(nullptr); }())) != static_cast<::System::Object*>(nullptr)))
    {
        (this->_playerNodeX = ::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(link->EntityPosition->get_X()) - static_cast<int32_t>((this->_origin).X)), ::ProjectZ::InGame::Things::Values::FieldWidth));
        (this->_playerNodeY = ::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(link->EntityPosition->get_Y()) - static_cast<int32_t>((this->_origin).Y)), ::ProjectZ::InGame::Things::Values::FieldHeight));
    }
    else
    {
        (this->_playerNodeX = (-2147483647-1));
        (this->_playerNodeY = (-2147483647-1));
    }
    float step = ((this->get__fadeTime() <= 0.0f) ? 1.0f : (::ProjectZ::Game1::DeltaTime / this->get__fadeTime()));
    (this->_fullyRevealed = true);
    {
        int32_t y = 0;
        for (; (y < this->_gridHeight); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_gridWidth); (x++))
                {
                    float target = (this->IsDiscovered(x, y) ? 0.0f : 1.0f);
                    float current = this->_fog->at(x, y);
                    if ((current != target))
                    {
                        (current = ((target > current) ? ::Microsoft::Xna::Framework::MathHelper::Min(target, (current + step)) : ::Microsoft::Xna::Framework::MathHelper::Max(target, (current - step))));
                        (this->_fog->at(x, y) = current);
                        (this->_nodeDirty->at(x, y) = true);
                        (this->_maskDirty = true);
                    }
                    if (((current > 0.0f) && this->CountsForReveal(x, y)))
                    {
                        (this->_fullyRevealed = false);
                    }
                }
            }
        }
    }
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    if ((!this->ResolveSource()))
    {
        return;
    }
    this->EnsureGrid();
    if ((this->_fullyRevealed || (static_cast<::System::Object*>(this->_maskTexture) == static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    this->UploadMask();
    int32_t desX = (static_cast<int32_t>((this->_origin).X) - ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t desY = (static_cast<int32_t>((this->_origin).Y) - ::ProjectZ::InGame::Things::Values::FieldHeight);
    int32_t desW = ((this->_gridWidth + 2) * ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t desH = ((this->_gridHeight + 2) * ::ProjectZ::InGame::Things::Values::FieldHeight);
    ::Microsoft::Xna::Framework::Rectangle destination = ::Microsoft::Xna::Framework::Rectangle(desX, desY, desW, desH);
    int32_t sourceX = (-this->SubDivX);
    int32_t sourceY = (-this->SubDivY);
    int32_t sourceW = ((this->_gridWidth + 2) * this->SubDivX);
    int32_t sourceH = ((this->_gridHeight + 2) * this->SubDivY);
    ::Microsoft::Xna::Framework::Rectangle source = ::Microsoft::Xna::Framework::Rectangle(sourceX, sourceY, sourceW, sourceH);
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), ::Microsoft::Xna::Framework::Graphics::BlendState::AlphaBlend, ::Microsoft::Xna::Framework::Graphics::SamplerState::LinearClamp, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::InGame::Map::MapManager::Camera->get_TransformMatrix())));
    spriteBatch->Draw(this->_maskTexture, destination, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(source)), (this->_fogColor * this->get__opacity()));
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::Dispose() -> void {
    {
        try
        {
            { auto __t1 = this->_maskTexture; if (__t1 != nullptr) { __t1->Dispose(); } };
        }
        catch (::System::Exception* ex)
        {
            {
                ::System::Diagnostics::Debug::WriteLine(::System::String::Concat(__S(3116), ::System::ToStr(ex)));
            }
        }
    }
    (this->_fog = static_cast<::System::Array2<float>*>(nullptr));
    (this->_maskTexture = static_cast<::Microsoft::Xna::Framework::Graphics::Texture2D*>(nullptr));
    (this->_nodeBuffer = static_cast<::System::Array<::Microsoft::Xna::Framework::Color>*>(nullptr));
    (this->_nodeDirty = static_cast<::System::Array2<bool>*>(nullptr));
    (this->_srcOverworld = static_cast<::System::Array2<bool>*>(nullptr));
    (this->_srcDungeon = static_cast<::ProjectZ::InGame::Things::GameManager_MiniMap*>(nullptr));
    (this->_gridWidth = 0);
    (this->_gridHeight = 0);
    (this->_builtSubDivX = 0);
    (this->_builtSubDivY = 0);
    (this->_builtSourceKey = static_cast<::System::String*>(nullptr));
    (this->_maskDirty = true);
    (this->_freezeActive = false);
    (this->_playerNodeX = (-2147483647-1));
    (this->_playerNodeY = (-2147483647-1));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::ResolveSource() -> bool {
    (this->_srcOverworld = static_cast<::System::Array2<bool>*>(nullptr));
    (this->_srcDungeon = static_cast<::ProjectZ::InGame::Things::GameManager_MiniMap*>(nullptr));
    ::ProjectZ::InGame::Things::GameManager* gameManager = ::ProjectZ::Game1::GameManager;
    ::ProjectZ::InGame::Map::Map* map = ([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t1 = gameManager; return __t1 != nullptr ? (::ProjectZ::InGame::Map::Map*)([&]() -> ::ProjectZ::InGame::Map::Map* { auto __t2 = __t1->MapManager; return __t2 != nullptr ? (::ProjectZ::InGame::Map::Map*)__t2->CurrentMap : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }()) : static_cast<::ProjectZ::InGame::Map::Map*>(nullptr); }());
    if ((static_cast<::System::Object*>(map) == static_cast<::System::Object*>(nullptr)))
    {
        return false;
    }
    if (((this->get__overworldFog() && map->IsOverworld) && (!map->Is2dMap)))
    {
        if ((static_cast<::System::Object*>(gameManager->MapVisibility) == static_cast<::System::Object*>(nullptr)))
        {
            return false;
        }
        (this->_srcOverworld = gameManager->MapVisibility);
        (this->_origin = ::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::GridOrigin);
        (this->_sourceKey = map->MapName);
        return true;
    }
    if (((this->get__dungeonFog() && map->IsDungeon) && (!map->Is2dMap)))
    {
        ::System::String* fullName = map->LocationFullName;
        ::ProjectZ::InGame::Things::GameManager_MiniMap* miniMap{};
        if (((::System::String::op_Equality(fullName, static_cast<::System::String*>(nullptr)) || (!gameManager->DungeonMaps->TryGetValue(fullName, miniMap))) || (static_cast<::System::Object*>(([&]() -> ::System::Array2<::ProjectZ::InGame::Things::GameManager_MiniMapTile>* { auto __t3 = miniMap; return __t3 != nullptr ? (::System::Array2<::ProjectZ::InGame::Things::GameManager_MiniMapTile>*)__t3->Tiles : static_cast<::System::Array2<::ProjectZ::InGame::Things::GameManager_MiniMapTile>*>(nullptr); }())) == static_cast<::System::Object*>(nullptr))))
        {
            return false;
        }
        (this->_srcDungeon = miniMap);
        (this->_origin = ::Microsoft::Xna::Framework::Vector2(static_cast<float>((map->MapOffsetX * ::ProjectZ::InGame::Things::Values::TileSize)), static_cast<float>((map->MapOffsetY * ::ProjectZ::InGame::Things::Values::TileSize))));
        (this->_sourceKey = fullName);
        return true;
    }
    return false;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::GetSourceSize(int32_t& width, int32_t& height) -> void {
    if ((static_cast<::System::Object*>(this->_srcOverworld) != static_cast<::System::Object*>(nullptr)))
    {
        (width = this->_srcOverworld->GetLength(0));
        (height = this->_srcOverworld->GetLength(1));
        return;
    }
    ::ProjectZ::InGame::Map::Map* map = ::ProjectZ::Game1::GameManager->MapManager->CurrentMap;
    int32_t fieldsX = ((((map->get_MapWidth() * ::ProjectZ::InGame::Things::Values::TileSize) + ::ProjectZ::InGame::Things::Values::FieldWidth) - 1) / ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t fieldsY = ((((map->get_MapHeight() * ::ProjectZ::InGame::Things::Values::TileSize) + ::ProjectZ::InGame::Things::Values::FieldHeight) - 1) / ::ProjectZ::InGame::Things::Values::FieldHeight);
    (width = ::System::Math::Min(this->_srcDungeon->Tiles->GetLength(0), ::System::Math::Max(1, fieldsX)));
    (height = ::System::Math::Min(this->_srcDungeon->Tiles->GetLength(1), ::System::Math::Max(1, fieldsY)));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::IsDiscovered(int32_t x, int32_t y) -> bool {
    if ((static_cast<::System::Object*>(this->_srcOverworld) != static_cast<::System::Object*>(nullptr)))
    {
        return this->_srcOverworld->at(x, y);
    }
    return (this->_srcDungeon->Tiles->at(x, y)).DiscoveryState;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::IsHiddenAt(float worldX, float worldY) -> bool {
    if ((!this->_freezeActive))
    {
        return false;
    }
    int32_t nodeX = ::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(::System::MathF::Floor(worldX)) - static_cast<int32_t>((this->_origin).X)), ::ProjectZ::InGame::Things::Values::FieldWidth);
    int32_t nodeY = ::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(::System::MathF::Floor(worldY)) - static_cast<int32_t>((this->_origin).Y)), ::ProjectZ::InGame::Things::Values::FieldHeight);
    if (((nodeX == this->_playerNodeX) && (nodeY == this->_playerNodeY)))
    {
        return false;
    }
    if (((((nodeX < 0) || (nodeY < 0)) || (nodeX >= this->_gridWidth)) || (nodeY >= this->_gridHeight)))
    {
        return false;
    }
    return (!this->IsDiscovered(nodeX, nodeY));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::NodeAt(float worldX, float worldY) -> ::Microsoft::Xna::Framework::Point {
    return ::Microsoft::Xna::Framework::Point(::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(::System::MathF::Floor(worldX)) - static_cast<int32_t>((this->_origin).X)), ::ProjectZ::InGame::Things::Values::FieldWidth), ::ProjectZ::InGame::Map::Map::FloorDiv((static_cast<int32_t>(::System::MathF::Floor(worldY)) - static_cast<int32_t>((this->_origin).Y)), ::ProjectZ::InGame::Things::Values::FieldHeight));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::CountsForReveal(int32_t x, int32_t y) -> bool {
    if ((static_cast<::System::Object*>(this->_srcOverworld) != static_cast<::System::Object*>(nullptr)))
    {
        return true;
    }
    return ((this->_srcDungeon->Tiles->at(x, y)).TileIndex >= 5);
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::EnsureGrid() -> void {
    (this->_sharpPercentage = ::Microsoft::Xna::Framework::MathHelper::Clamp(this->get__sharpness(), 0.0f, 1.0f));
    (this->SubDivX = ::System::Math::Max(1, static_cast<int32_t>(((static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth) * 0.5f) * this->_sharpPercentage))));
    (this->SubDivY = ::System::Math::Max(1, static_cast<int32_t>(((static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight) * 0.5f) * this->_sharpPercentage))));
    int32_t width{};
    int32_t height{};
    this->GetSourceSize(width, height);
    if ((((((((static_cast<::System::Object*>(this->_fog) != static_cast<::System::Object*>(nullptr)) && (this->_gridWidth == width)) && (this->_gridHeight == height)) && (this->_builtSubDivX == this->SubDivX)) && (this->_builtSubDivY == this->SubDivY)) && ::System::String::op_Equality(this->_builtSourceKey, this->_sourceKey)) && (static_cast<::System::Object*>(this->_maskTexture) != static_cast<::System::Object*>(nullptr))))
    {
        return;
    }
    (this->_gridWidth = width);
    (this->_gridHeight = height);
    (this->_builtSubDivX = this->SubDivX);
    (this->_builtSubDivY = this->SubDivY);
    (this->_builtSourceKey = this->_sourceKey);
    (this->_fog = ::System::Array2<float>::New(width, height));
    (this->_nodeDirty = ::System::Array2<bool>::New(width, height));
    (this->_fullyRevealed = true);
    {
        int32_t y = 0;
        for (; (y < height); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < width); (x++))
                {
                    (this->_fog->at(x, y) = (this->IsDiscovered(x, y) ? 0.0f : 1.0f));
                    (this->_nodeDirty->at(x, y) = true);
                    if (((this->_fog->at(x, y) > 0.0f) && this->CountsForReveal(x, y)))
                    {
                        (this->_fullyRevealed = false);
                    }
                }
            }
        }
    }
    { auto __t1 = this->_maskTexture; if (__t1 != nullptr) { __t1->Dispose(); } };
    (this->_maskTexture = ::System::gc_new<::Microsoft::Xna::Framework::Graphics::Texture2D>(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), (width * this->SubDivX), (height * this->SubDivY)));
    (this->_nodeBuffer = ::System::Array<::Microsoft::Xna::Framework::Color>::New((this->SubDivX * this->SubDivY)));
    (this->_maskDirty = true);
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::UploadMask() -> void {
    if ((!this->_maskDirty))
    {
        return;
    }
    {
        int32_t y = 0;
        for (; (y < this->_gridHeight); (y++))
        {
            {
                int32_t x = 0;
                for (; (x < this->_gridWidth); (x++))
                {
                    if ((!this->_nodeDirty->at(x, y)))
                    {
                        continue;
                    }
                    uint8_t alpha = static_cast<uint8_t>(::Microsoft::Xna::Framework::MathHelper::Clamp((this->_fog->at(x, y) * 255.0f), 0.0f, 255.0f));
                    ::Microsoft::Xna::Framework::Color texel = ::Microsoft::Xna::Framework::Color(alpha, alpha, alpha, alpha);
                    {
                        int32_t i = 0;
                        for (; (i < this->_nodeBuffer->get_Length()); (i++))
                        {
                            (this->_nodeBuffer->at(i) = texel);
                        }
                    }
                    ::Microsoft::Xna::Framework::Rectangle block = ::Microsoft::Xna::Framework::Rectangle((x * this->SubDivX), (y * this->SubDivY), this->SubDivX, this->SubDivY);
                    this->_maskTexture->SetData<::Microsoft::Xna::Framework::Color>(0, ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(block)), this->_nodeBuffer, 0, this->_nodeBuffer->get_Length());
                    (this->_nodeDirty->at(x, y) = false);
                }
            }
        }
    }
    (this->_maskDirty = false);
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::WorldToField(::Microsoft::Xna::Framework::Vector2 worldPosition) -> ::Microsoft::Xna::Framework::Point {
    return ::Microsoft::Xna::Framework::Point(static_cast<int32_t>(::System::MathF::Floor((((worldPosition).X - (::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::GridOrigin).X) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldWidth)))), static_cast<int32_t>(::System::MathF::Floor((((worldPosition).Y - (::ProjectZ::InGame::GameObjects::Identifiers::ObjOverworld::GridOrigin).Y) / static_cast<float>(::ProjectZ::InGame::Things::Values::FieldHeight)))));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get_FreezeActive() -> bool {
    return this->_freezeActive;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get__overworldFog() -> bool {
    return (::ProjectZ::InGame::Things::GameSettings::ModernFogEnabled && ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) || (::ProjectZ::InGame::Things::GameSettings::CameraMode == 2)));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get__dungeonFog() -> bool {
    return (::ProjectZ::InGame::Things::GameSettings::ModernFogDungeon && ((!::ProjectZ::InGame::Map::Camera::get_ClassicMode()) || (::ProjectZ::InGame::Things::GameSettings::CameraMode == 2)));
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get__sharpness() -> float {
    return ::ProjectZ::InGame::Things::GameSettings::ModernFogSharp;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get__opacity() -> float {
    return ::ProjectZ::InGame::Things::GameSettings::ModernFogOpacity;
}

auto ::ProjectZ::InGame::Map::DiscoveryFog::get__fadeTime() -> float {
    return static_cast<float>(::ProjectZ::InGame::Things::GameSettings::ModernFogFade);
}

// ---- MariaCliffSequence.cs
auto ::ProjectZ::InGame::Overlay::Sequences::MarinCliffSequence::__ctor() -> ::ProjectZ::InGame::Overlay::Sequences::MarinCliffSequence* {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::__ctor();
    (this->_sequenceWidth = 160);
    (this->_sequenceHeight = 144);
    (this->_usePixelGrid = true);
    return this;
}

auto ::ProjectZ::InGame::Overlay::Sequences::MarinCliffSequence::OnStart() -> void {
    this->Sprites->Clear();
    this->SpriteDict->Clear();
    ::Microsoft::Xna::Framework::Vector2 position = ::Microsoft::Xna::Framework::Vector2::get_Zero();
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqSprite>())->__ctor(__S(321), position, 0, false)));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>(([&]() -> ::ProjectZ::InGame::Overlay::Sequences::SeqAnimation* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(322), __S(314), ::Microsoft::Xna::Framework::Vector2(((position).X + 99.0f), ((position).Y + 40.0f)), 1); (__t1->Shader = ::ProjectZ::InGame::Graphics::Resources::ColorShader); (__t1->Color = ::ProjectZ::Game1::GameManager->get_CloakColor()); return __t1; }())));
    this->Sprites->Add(static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqAnimation>())->__ctor(__S(322), __S(316), ::Microsoft::Xna::Framework::Vector2(((position).X + 81.0f), ((position).Y + 56.0f)), 1)));
    this->AddDrawable(__S(323), static_cast<::ProjectZ::InGame::Overlay::Sequences::SeqDrawable*>((::System::gc_alloc<::ProjectZ::InGame::Overlay::Sequences::SeqColor>())->__ctor(::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((position).X), static_cast<int32_t>((position).Y), 160, 144), ::Microsoft::Xna::Framework::Color::get_Transparent(), 5)));
    ::System::String* letterRead = ::ProjectZ::Game1::GameManager->SaveManager->GetString_s(__S(324));
    if ((!::System::String::IsNullOrEmpty(letterRead)))
    {
        if (::System::String::op_Equality(letterRead, __S(73)))
        {
            ::ProjectZ::InGame::SaveLoad::AchievementManager::Earn(46, true);
        }
        ::ProjectZ::Game1::GameManager->SaveManager->RemoveString(__S(324));
    }
    ::ProjectZ::Game1::GameManager->StartDialogPath(__S(325));
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::OnStart();
}

auto ::ProjectZ::InGame::Overlay::Sequences::MarinCliffSequence::Update() -> void {
    this->::ProjectZ::InGame::Overlay::Sequences::GameSequence::Update();
    (this->_birdSoundCounter -= ::ProjectZ::Game1::DeltaTime);
    if ((this->_birdSoundCounter < 0.0f))
    {
        (this->_birdSoundCounter += static_cast<float>(::ProjectZ::Game1::RandomNumber->Next(1000, 3500)));
        ::ProjectZ::Game1::AudioManager->PlaySoundEffect_s_b_f_f_b_f(__S(284), true, 1.0f, 0.0f, false, 0.0f);
    }
}

// ---- CopyPage.cs
auto ::ProjectZ::InGame::Pages::CopyPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::CopyPage* {
    this->_fromSaveSlot = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New(4);
    this->_saveFromNames = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->_toSaveSlot = ::System::Array<::ProjectZ::InGame::Interface::InterfaceListLayout*>::New(4);
    this->_saveToNames = ::System::Array<::ProjectZ::InGame::Interface::InterfaceLabel*>::New(4);
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    ::Microsoft::Xna::Framework::Point saveButtonRec = ::Microsoft::Xna::Framework::Point(120, 22);
    ::ProjectZ::InGame::Interface::InterfaceListLayout* _mainLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, height)); (__t1->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t1->Selectable = true); return __t1; }());
    _mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3127), ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    ::ProjectZ::InGame::Interface::InterfaceListLayout* fromToLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)))); (__t2->HorizontalMode = true); (__t2->Selectable = true); return __t2; }());
    {
        ::ProjectZ::InGame::Interface::InterfaceListLayout* fromSaveSlot = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t3 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t3->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)))); return __t3; }());
        fromSaveSlot->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3128))));
        {
            int32_t i = 0;
            for (; (i < 4); (i++))
            {
                ::ProjectZ::InGame::Interface::InterfaceGravityLayout* _saveButtonLayouts = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceGravityLayout* { auto __t4 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceGravityLayout>())->__ctor(); (__t4->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); return __t4; }());
                int32_t numberWidth = 17;
                ::ProjectZ::InGame::Interface::InterfaceLabel* saveSlotNumber = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t5 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point(numberWidth, 12), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t5->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); __t5->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(17)); return __t5; }());
                saveSlotNumber->SetText(::System::Prim<int32_t>::ToString((i + 1)));
                _saveButtonLayouts->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveSlotNumber));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* saveInfoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t6 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t6->HorizontalMode = true); (__t6->Size = ::Microsoft::Xna::Framework::Point(((saveButtonRec).X - numberWidth), (saveButtonRec).Y)); (__t6->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); return __t6; }());
                {
                    int32_t rightWidth = ((saveButtonRec).X - numberWidth);
                    ::ProjectZ::InGame::Interface::InterfaceListLayout* middle = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t7 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t7->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t7->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); (__t7->Size = ::Microsoft::Xna::Framework::Point(rightWidth, 30)); return __t7; }());
                    middle->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_saveFromNames->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t8 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((rightWidth - 3), 12), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t8->Margin = ::Microsoft::Xna::Framework::Point(1, 0)); __t8->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(18)); return __t8; }()))));
                    saveInfoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(middle));
                }
                _saveButtonLayouts->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveInfoLayout));
                ::ProjectZ::InGame::Interface::InterfaceButton* _saveButtons = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t9 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0(); (__t9->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(_saveButtonLayouts)); (__t9->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); (__t9->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); return __t9; }());
                (this->_fromSaveSlot->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t10 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t10->HorizontalMode = true); (__t10->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); (__t10->AutoSize = true); return __t10; }()));
                this->_fromSaveSlot->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(_saveButtons));
                fromSaveSlot->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_fromSaveSlot->at(i)));
            }
        }
        fromToLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(fromSaveSlot));
        fromToLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t11 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3129)); (__t11->Size = ::Microsoft::Xna::Framework::Point(6, 7)); (__t11->Margin = ::Microsoft::Xna::Framework::Point(10, 10)); return __t11; }())));
        ::ProjectZ::InGame::Interface::InterfaceListLayout* toSaveSlot = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t12 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t12->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)))); (__t12->Selectable = true); return __t12; }());
        toSaveSlot->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s(__S(3130))));
        {
            int32_t i = 0;
            for (; (i < 4); (i++))
            {
                ::ProjectZ::InGame::Interface::InterfaceGravityLayout* _saveButtonLayouts = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceGravityLayout* { auto __t13 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceGravityLayout>())->__ctor(); (__t13->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); return __t13; }());
                int32_t numberWidth = 17;
                ::ProjectZ::InGame::Interface::InterfaceLabel* saveSlotNumber = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t14 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point(numberWidth, 12), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t14->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); __t14->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(17)); return __t14; }());
                saveSlotNumber->SetText(::System::Prim<int32_t>::ToString((i + 1)));
                _saveButtonLayouts->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveSlotNumber));
                ::ProjectZ::InGame::Interface::InterfaceListLayout* saveInfoLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t15 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t15->HorizontalMode = true); (__t15->Size = ::Microsoft::Xna::Framework::Point(((saveButtonRec).X - numberWidth), (saveButtonRec).Y)); (__t15->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); return __t15; }());
                {
                    int32_t rightWidth = ((saveButtonRec).X - numberWidth);
                    ::ProjectZ::InGame::Interface::InterfaceListLayout* middle = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t16 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t16->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Left); (__t16->Margin = ::Microsoft::Xna::Framework::Point(2, 0)); (__t16->Size = ::Microsoft::Xna::Framework::Point(rightWidth, 30)); return __t16; }());
                    middle->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((this->_saveToNames->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceLabel* { auto __t17 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_s_Point_Point(static_cast<::System::String*>(nullptr), ::Microsoft::Xna::Framework::Point((rightWidth - 3), 12), ::Microsoft::Xna::Framework::Point::get_Zero()); (__t17->Margin = ::Microsoft::Xna::Framework::Point(1, 0)); __t17->set_TextAlignment(static_cast<::ProjectZ::InGame::Interface::InterfaceElement_Gravities>(18)); return __t17; }()))));
                    saveInfoLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(middle));
                }
                _saveButtonLayouts->AddElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(saveInfoLayout));
                auto slotIndex = ::System::gc_new<::System::Cell<int32_t>>(i);
                ::ProjectZ::InGame::Interface::InterfaceButton* _saveButtons = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceButton* { auto __t18 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_0(); (__t18->InsideElement = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(_saveButtonLayouts)); (__t18->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, (saveButtonRec).Y)); (__t18->Margin = ::Microsoft::Xna::Framework::Point(0, 2)); (__t18->ClickFunction = ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this), slotIndex}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
                    {
                        this->OnSelectSave(slotIndex->v);
                        return;
                    })); return __t18; }());
                (this->_toSaveSlot->at(i) = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t19 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t19->HorizontalMode = true); (__t19->Gravity = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Right); (__t19->AutoSize = true); (__t19->Selectable = true); return __t19; }()));
                this->_toSaveSlot->at(i)->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(_saveButtons));
                toSaveSlot->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toSaveSlot->at(i)));
            }
        }
        fromToLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(toSaveSlot));
        _mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(fromToLayout));
    }
    {
        ::ProjectZ::InGame::Interface::InterfaceListLayout* menuBottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t20 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t20->Size = ::Microsoft::Xna::Framework::Point((saveButtonRec).X, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t20->HorizontalMode = true); (__t20->Selectable = true); return __t20; }());
        menuBottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(60, 20), ::Microsoft::Xna::Framework::Point(2, 4), __S(3131), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({static_cast<::System::Object*>(this)}, [=, this](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
            {
                this->Abort();
                return;
            }))));
        _mainLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(menuBottomBar));
    }
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(_mainLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::CopyPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    ::System::Object* selectedSlot{};
    if (((static_cast<::System::Object*>(intent) != static_cast<::System::Object*>(nullptr)) && intent->TryGetValue(__S(3132), selectedSlot)))
    {
        (this->_sourceSlotIndex = ::System::unbox<int32_t>(selectedSlot));
    }
    this->UpdateUi();
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::CopyPage::OnReturn(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::OnReturn(intent);
    ::System::Object* copyFile{};
    if ((((static_cast<::System::Object*>(intent) != static_cast<::System::Object*>(nullptr)) && intent->TryGetValue(__S(3126), copyFile)) && ::System::unbox<bool>(copyFile)))
    {
        ::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* popIntent = ::System::gc_new<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>>();
        popIntent->Add(__S(3133), ::System::box<int32_t>(this->_targetSlotIndex));
        ::ProjectZ::Game1::UiPageManager->PopPage(popIntent, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
    }
}

auto ::ProjectZ::InGame::Pages::CopyPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Update(pressedButtons, gameTime);
    if (::ProjectZ::InGame::Controls::ControlHandler::ButtonPressed(::ProjectZ::InGame::Controls::ControlHandler::CancelButton, false))
    {
        this->Abort();
    }
}

auto ::ProjectZ::InGame::Pages::CopyPage::Abort() -> void {
    ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, false);
}

auto ::ProjectZ::InGame::Pages::CopyPage::OnSelectSave(int32_t slotIndex) -> void {
    (this->_targetSlotIndex = slotIndex);
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::CopyConfirmationPage>(), static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::Fade);
}

auto ::ProjectZ::InGame::Pages::CopyPage::UpdateUi() -> void {
    {
        int32_t i = 0;
        for (; (i < 4); (i++))
        {
            ::System::String* slotName = ((static_cast<::System::Object*>(::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)) == static_cast<::System::Object*>(nullptr)) ? ::ProjectZ::Game1::LanguageManager->GetString(__S(3134), __S(38), false, false) : ::ProjectZ::InGame::SaveLoad::SaveStateManager::SaveStates->at(i)->Name);
            if ((i == this->_sourceSlotIndex))
            {
                this->_fromSaveSlot->at(i)->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
                this->_saveFromNames->at(i)->SetText(slotName);
            }
            this->_fromSaveSlot->at(i)->set_Visible((i == this->_sourceSlotIndex));
            this->_toSaveSlot->at(i)->set_Visible((i != this->_sourceSlotIndex));
            this->_saveToNames->at(i)->SetText(slotName);
        }
    }
}

// ---- ModifierSettingsPage.cs
auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::__ctor(int32_t width, int32_t height) -> ::ProjectZ::InGame::Pages::ModifierSettingsPage* {
    this->_tooltips = ::System::gc_new<::System::Collections::Generic::List<::System::String*>>();
    this->::ProjectZ::InGame::Interface::InterfacePage::__ctor();
    (this->EnableTooltips = true);
    int32_t buttonWidth = 320;
    int32_t buttonHeight = 14;
    int32_t sliderHeight = 12;
    (this->_modifiersLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t1 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t1->Size = ::Microsoft::Xna::Framework::Point(width, (height - 12))); (__t1->Selectable = true); return __t1; }()));
    this->_modifiersLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceLabel>())->__ctor_SpriteFont_s_Point_Point(::ProjectZ::InGame::Graphics::Resources::GameHeaderFont, __S(3397), ::Microsoft::Xna::Framework::Point(buttonWidth, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuHeaderSize))), ::Microsoft::Xna::Framework::Point(0, 0))));
    (this->_contentLayout = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t2 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t2->Size = ::Microsoft::Xna::Framework::Point(width, (static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuContentSize)) - 12))); (__t2->Selectable = true); (__t2->ContentAlignment = ::ProjectZ::InGame::Interface::InterfaceElement_Gravities::Top); (__t2->Scrollable = true); return __t2; }()));
    (this->_sliderEnemyHitPoints = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t12 = ([&]() { auto __t3 = __S(3398); auto __t4 = buttonWidth; auto __t5 = sliderHeight; auto __t6 = ::Microsoft::Xna::Framework::Point(1, 1); auto __t7 = 0; auto __t8 = 30; auto __t9 = 1; auto __t10 = ::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP; auto __t11 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::EnemyBonusHP = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t3, __t4, __t5, __t6, __t7, __t8, __t9, __t10, __t11); }()); (__t12->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->EnemyHPSliderAdjustment(number);
        })); return __t12; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderEnemyHitPoints));
    this->_tooltips->Add(__S(3399));
    (this->_sliderDamageTaken = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t22 = ([&]() { auto __t13 = __S(3400); auto __t14 = buttonWidth; auto __t15 = sliderHeight; auto __t16 = ::Microsoft::Xna::Framework::Point(1, 1); auto __t17 = 0; auto __t18 = 40; auto __t19 = 1; auto __t20 = ::ProjectZ::InGame::Things::GameSettings::DamageFactor; auto __t21 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::DamageFactor = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t13, __t14, __t15, __t16, __t17, __t18, __t19, __t20, __t21); }()); (__t22->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->DamageTakenSliderAdjustment(number);
        })); return __t22; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderDamageTaken));
    this->_tooltips->Add(__S(3401));
    (this->_sliderDamageCooldown = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t32 = ([&]() { auto __t23 = __S(3402); auto __t24 = buttonWidth; auto __t25 = sliderHeight; auto __t26 = ::Microsoft::Xna::Framework::Point(1, 1); auto __t27 = 0; auto __t28 = 100; auto __t29 = 1; auto __t30 = ::ProjectZ::InGame::Things::GameSettings::DmgCooldown; auto __t31 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::DmgCooldown = number);
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t23, __t24, __t25, __t26, __t27, __t28, __t29, __t30, __t31); }()); (__t32->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->DamageCooldownSliderAdjustment(number);
        })); return __t32; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderDamageCooldown));
    this->_tooltips->Add(__S(3403));
    (this->_sliderMovementSpeed = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceSlider* { auto __t42 = ([&]() { auto __t33 = __S(3404); auto __t34 = buttonWidth; auto __t35 = sliderHeight; auto __t36 = ::Microsoft::Xna::Framework::Point(1, 1); auto __t37 = 0; auto __t38 = 10; auto __t39 = 1; auto __t40 = static_cast<int32_t>(::System::MathF::Round((::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded * 10.0f))); auto __t41 = ::System::Delegate<void(int32_t)>::New({}, [=](int32_t number) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MoveSpeedAdded = (static_cast<float>(number) / 10.0f));
            return;
        }); return (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceSlider>())->__ctor_s_i_i_Point_i_i_i_i_BFunction(__t33, __t34, __t35, __t36, __t37, __t38, __t39, __t40, __t41); }()); (__t42->SetString = ::System::Delegate<::System::String*(int32_t)>::New({static_cast<::System::Object*>(this)}, [=, this](int32_t number) -> ::System::String*
        {
            return this->AddedMoveSpeedSliderAdjustment(number);
        })); return __t42; }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_sliderMovementSpeed));
    this->_tooltips->Add(__S(3405));
    (this->_toggleNoHeartDrops = ([&]() { auto __t43 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t44 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t45 = __S(3406); auto __t46 = ::ProjectZ::InGame::Things::GameSettings::NoHeartDrops; auto __t47 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::NoHeartDrops = newState);
            return;
        }); auto __t48 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t49 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t43, __t44, __t45, __t46, __t47, __t48, __t49); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleNoHeartDrops));
    this->_tooltips->Add(__S(3407));
    (this->_toggleNoDmgLaunch = ([&]() { auto __t50 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t51 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t52 = __S(3408); auto __t53 = ::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch; auto __t54 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::NoDamageLaunch = newState);
            return;
        }); auto __t55 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t56 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t50, __t51, __t52, __t53, __t54, __t55, __t56); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleNoDmgLaunch));
    this->_tooltips->Add(__S(3409));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight), ::Microsoft::Xna::Framework::Point(1, 2), __S(3410), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->ChangePage_Type(::System::TypeOf<::ProjectZ::InGame::Pages::SwordInteractPage>());
            return;
        }))));
    this->_tooltips->Add(__S(3411));
    (this->_toggleMirrorReflects = ([&]() { auto __t57 = ::Microsoft::Xna::Framework::Point(buttonWidth, buttonHeight); auto __t58 = ::Microsoft::Xna::Framework::Point(5, 2); auto __t59 = __S(3412); auto __t60 = ::ProjectZ::InGame::Things::GameSettings::MirrorReflects; auto __t61 = ::System::Delegate<void(bool)>::New({}, [=](bool newState) -> void
        {
            (::ProjectZ::InGame::Things::GameSettings::MirrorReflects = newState);
            return;
        }); auto __t62 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); auto __t63 = ::System::Nullable<::Microsoft::Xna::Framework::Color>(); return ::ProjectZ::InGame::Interface::InterfaceToggle::GetToggleButton(__t57, __t58, __t59, __t60, __t61, __t62, __t63); }()));
    this->_contentLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_toggleMirrorReflects));
    this->_tooltips->Add(__S(3413));
    (this->_bottomBar = ([&]() -> ::ProjectZ::InGame::Interface::InterfaceListLayout* { auto __t64 = (::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceListLayout>())->__ctor(); (__t64->Size = ::Microsoft::Xna::Framework::Point(width, static_cast<int32_t>((static_cast<double>(height) * ::ProjectZ::InGame::Things::Values::MenuFooterSize)))); (__t64->Selectable = true); (__t64->HorizontalMode = true); return __t64; }()));
    this->_bottomBar->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>((::System::gc_alloc<::ProjectZ::InGame::Interface::InterfaceButton>())->__ctor_Point_Point_s_BFunction(::Microsoft::Xna::Framework::Point(100, 18), ::Microsoft::Xna::Framework::Point(2, 4), __S(3197), ::System::Delegate<void(::ProjectZ::InGame::Interface::InterfaceElement*)>::New({}, [=](::ProjectZ::InGame::Interface::InterfaceElement* element) -> void
        {
            ::ProjectZ::Game1::UiPageManager->PopPage(static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::RightToLeft, false);
            return;
        }))));
    this->_modifiersLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_contentLayout));
    this->_modifiersLayout->AddElement_InterfaceElement(static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_bottomBar));
    (this->PageLayout = static_cast<::ProjectZ::InGame::Interface::InterfaceElement*>(this->_modifiersLayout));
    return this;
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetEnemyHitPoints(int32_t value) -> void {
    this->_sliderEnemyHitPoints->SetValue(value);
    ::ProjectZ::InGame::GameObjects::EnemyLives::RestoreDefaultHP();
    ::ProjectZ::InGame::GameObjects::EnemyLives::AddToEnemyHP(value);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetDamageTaken(int32_t value) -> void {
    this->_sliderDamageTaken->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetDamageCooldown(int32_t value) -> void {
    this->_sliderDamageCooldown->SetValue(value);
    (::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime = (::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime * ::ProjectZ::InGame::Things::GameSettings::DmgCooldown));
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetMovementSpeed(int32_t value) -> void {
    this->_sliderMovementSpeed->SetValue(value);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetNoHeartDrops(bool state) -> void {
    this->_toggleNoHeartDrops->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetNoDamageLaunch(bool state) -> void {
    this->_toggleNoDmgLaunch->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::SetMirrorReflects(bool state) -> void {
    this->_toggleMirrorReflects->get_Toggle()->SetValue(state);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::OnLoad(::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>* intent) -> void {
    this->_bottomBar->Deselect(false);
    this->_bottomBar->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Left, false);
    this->_bottomBar->Deselect(false);
    this->PageLayout->Deselect(false);
    this->PageLayout->Select(::ProjectZ::InGame::Interface::InterfaceElement_Directions::Top, false);
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::Update(::ProjectZ::InGame::Controls::CButtons pressedButtons, ::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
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

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::EnemyHPSliderAdjustment(int32_t number) -> ::System::String* {
    ::ProjectZ::InGame::GameObjects::EnemyLives::RestoreDefaultHP();
    ::ProjectZ::InGame::GameObjects::EnemyLives::AddToEnemyHP(number);
    return ::System::String::Concat(__S(61), ::System::ToStr(number));
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::DamageTakenSliderAdjustment(int32_t number) -> ::System::String* {
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr((static_cast<double>(number) * 0.25))), __S(1359));
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::DamageCooldownSliderAdjustment(int32_t number) -> ::System::String* {
    (::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime = (::ProjectZ::InGame::GameObjects::ObjLink::BlinkTime * ::ProjectZ::InGame::Things::GameSettings::DmgCooldown));
    return ::System::String::Concat(::System::String::Concat(::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(number)), __S(3414)), ::System::ToStr(::ProjectZ::InGame::GameObjects::ObjLink::CooldownTime)), __S(3415));
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::AddedMoveSpeedSliderAdjustment(int32_t number) -> ::System::String* {
    float addmove = (static_cast<float>(number) / 10.0f);
    int32_t percent = (number * 10);
    ::ProjectZ::InGame::Map::MapManager::ObjLink->AlterMoveSpeed(addmove);
    return ::System::String::Concat(::System::String::Concat(__S(61), ::System::ToStr(percent)), __S(3203));
}

auto ::ProjectZ::InGame::Pages::ModifierSettingsPage::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch, ::Microsoft::Xna::Framework::Vector2 position, float height, float alpha) -> void {
    this->::ProjectZ::InGame::Interface::InterfacePage::Draw(spriteBatch, position, height, alpha);
    if (this->_showTooltip)
    {
        ::System::String* tooltipText = ::ProjectZ::InGame::Interface::PageTooltip::GetTooltipIndex(this->_modifiersLayout, this->_contentLayout, this->_tooltips);
        ::ProjectZ::InGame::Interface::PageTooltip::Draw(spriteBatch, tooltipText);
    }
}

// ---- MenuScreen.cs
auto ::ProjectZ::InGame::Screens::MenuScreen::__ctor(::System::String* screenId) -> ::ProjectZ::InGame::Screens::MenuScreen* {
    this->_linkAnimation = (::System::gc_alloc<::ProjectZ::InGame::GameObjects::Base::Animator>())->__ctor();
    this->::ProjectZ::InGame::Screens::Screen::__ctor(screenId);
    return this;
}

auto ::ProjectZ::InGame::Screens::MenuScreen::Load(::Microsoft::Xna::Framework::Content::ContentManager* content) -> void {
    (this->_menuWidth = (::ProjectZ::InGame::Things::Values::MinWidth - 32));
    (this->_menuHeight = (::ProjectZ::InGame::Things::Values::get_MinHeight() - (::ProjectZ::Game1::get_PlatformPresentation()->get_UseCompactMenus() ? 16 : 32)));
    this->SetMenuBorderTexture(content, ::ProjectZ::InGame::Things::GameSettings::MenuBorder);
    (this->_linkAnimation = ::ProjectZ::InGame::SaveLoad::AnimatorSaveLoad::LoadAnimator(__S(3157), false));
    this->_linkAnimation->Play_s(__S(96));
}

auto ::ProjectZ::InGame::Screens::MenuScreen::SetMenuBorderTexture(::Microsoft::Xna::Framework::Content::ContentManager* content, int32_t index_) -> void {
    ::System::String* backgroundPath = ::System::IO::Path::Combine(::ProjectZ::InGame::Things::Values::get_PathGraphicsMods(), __S(3743));
    if (((index_ == 0) && ::ProjectZ::InGame::Things::GameFS::Exists(backgroundPath)))
    {
        ::System::IO::Stream* stream = ::ProjectZ::InGame::Things::GameFS::OpenRead(backgroundPath);
        ::System::Finally __dispose_stream([&]{ if (stream) stream->Dispose(); });
        ::Microsoft::Xna::Framework::Graphics::Texture2D* customBorder = ::Microsoft::Xna::Framework::Graphics::Texture2D::FromStream(::ProjectZ::Game1::Graphics->get_GraphicsDevice(), stream);
        ::ProjectZ::InGame::Graphics::HdTexture::InferScale(customBorder, content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3744)), backgroundPath);
        (this->_sprBackground = customBorder);
        return;
    }
    else
    {
        ::Microsoft::Xna::Framework::Graphics::Texture2D* texture = ([&]() -> ::Microsoft::Xna::Framework::Graphics::Texture2D* {  auto __t1 = index_; {  if ((__t1 == 0)) return content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3744)); } {  if ((__t1 == 1)) return content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3745)); } {  if ((__t1 == 2)) return content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3746)); } {  if (true) return content->Load<::Microsoft::Xna::Framework::Graphics::Texture2D*>(__S(3744)); } return ::System::switch_fail<::Microsoft::Xna::Framework::Graphics::Texture2D*>(); }());
        (this->_sprBackground = texture);
    }
}

auto ::ProjectZ::InGame::Screens::MenuScreen::OnLoad() -> void {
    ::ProjectZ::Game1::UiPageManager->ClearStack();
    ::ProjectZ::Game1::UiPageManager->ChangePage_Type_Dictionaryso_TransitionAnimation_TransitionAnimation(::System::TypeOf<::ProjectZ::InGame::Pages::MainMenuPage>(), static_cast<::System::Collections::Generic::Dictionary<::System::String*, ::System::Object*>*>(nullptr), ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom, ::ProjectZ::InGame::Pages::PageManager_TransitionAnimation::TopToBottom);
    ::ProjectZ::Game1::AudioManager->ResetMusic();
    ::ProjectZ::Game1::AudioManager->SetMusic(16, 0, true);
    ::ProjectZ::Game1::AudioManager->SetMusicVolumeMultiplier(1.0f);
    ::ProjectZ::Game1::AudioManager->PlayMusic(true);
}

auto ::ProjectZ::InGame::Screens::MenuScreen::Update(::Microsoft::Xna::Framework::GameTime* gameTime) -> void {
    (this->_backgroundWidth = static_cast<int32_t>(((::System::Math::Ceiling(((static_cast<double>(::ProjectZ::Game1::WindowWidth) / static_cast<double>((32.0f * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))) + 1.0)) * 32.0) * static_cast<double>(::ProjectZ::InGame::Screens::MenuScreen::get__scale()))));
    (this->_menuRectangle = ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - ((static_cast<float>(this->_menuWidth) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 2.0f))), static_cast<int32_t>((static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)) - ((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 2.0f))), static_cast<int32_t>((static_cast<float>(this->_menuWidth) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), static_cast<int32_t>((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))));
    ((this->_menuRectangle).X = static_cast<int32_t>(((static_cast<float>((this->_menuRectangle).X) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())));
    ((this->_menuRectangle).Y = static_cast<int32_t>(((static_cast<float>((this->_menuRectangle).Y) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())));
    int32_t borderTileWidth = ::ProjectZ::InGame::Graphics::HdTexture::LogicalWidth(this->_sprBackground);
    int32_t borderTileHeight = ::ProjectZ::InGame::Graphics::HdTexture::LogicalHeight(this->_sprBackground);
    (this->_topBar = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((((static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)) - ((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 2.0f)) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / static_cast<float>(borderTileHeight))))) * borderTileHeight));
    (this->_bottomBar = (static_cast<int32_t>(::System::Math::Ceiling(static_cast<double>((((static_cast<float>((::ProjectZ::Game1::WindowHeight / 2)) - ((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 2.0f)) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / static_cast<float>(borderTileHeight))))) * borderTileHeight));
    (this->_posX = static_cast<int32_t>(((::System::Math::Ceiling(static_cast<double>(((static_cast<float>((this->_menuRectangle).X) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 32.0f))) * 32.0) - static_cast<double>((static_cast<float>((this->_menuRectangle).X) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale())))));
    (this->_leftBar = static_cast<int32_t>((::System::Math::Ceiling(static_cast<double>((((static_cast<float>((::ProjectZ::Game1::WindowWidth / 2)) - ((static_cast<float>(this->_menuWidth) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / 2.0f)) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale()) / static_cast<float>(borderTileWidth)))) * static_cast<double>(borderTileWidth))));
    (this->_rightBar = this->_leftBar);
}

auto ::ProjectZ::InGame::Screens::MenuScreen::Draw(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    spriteBatch->Draw(::ProjectZ::InGame::Graphics::Resources::SprWhite, this->_menuRectangle, ::Microsoft::Xna::Framework::Color::get_Black());
    {
        ::ProjectZ::InGame::Controls::CButtons button = (::ProjectZ::InGame::Controls::ControlHandler::get_ReverseSettingsLabels() ? ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton : ::ProjectZ::InGame::Controls::ControlHandler::CancelButton);
        ::System::String* backStr = __S(0);
        if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Keys->get_Length() > 0)))
        {
            (backStr = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(0)));
        }
        if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::CancelButton)->Buttons->get_Length() > 0)))
        {
            (backStr = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(0)));
        }
        ::System::String* strType = ::ProjectZ::Game1::LanguageManager->GetString(__S(3747), __S(38), false, false);
        ::System::String* backHelp = ::System::String::Concat(::System::String::Concat(backStr, __S(363)), strType);
        ::Microsoft::Xna::Framework::Vector2 backTextSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(backHelp);
        ::Microsoft::Xna::Framework::Vector2 backPos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_menuRectangle).X) + (2.0f * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), (static_cast<float>((this->_menuRectangle).get_Bottom()) - ((backTextSize).Y * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, backHelp, backPos, ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Screens::MenuScreen::get__scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    {
        ::ProjectZ::InGame::Controls::CButtons button = (::ProjectZ::InGame::Controls::ControlHandler::get_ReverseSettingsLabels() ? ::ProjectZ::InGame::Controls::ControlHandler::CancelButton : ::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton);
        ::System::String* selectStr = __S(0);
        if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton)->Keys->get_Length() > 0)))
        {
            (selectStr = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(0)));
        }
        if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::ControlHandler::ConfirmButton)->Buttons->get_Length() > 0)))
        {
            (selectStr = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(0)));
        }
        ::System::String* strType = ::ProjectZ::Game1::LanguageManager->GetString(__S(3748), __S(38), false, false);
        ::System::String* inputHelp = ::System::String::Concat(::System::String::Concat(selectStr, __S(363)), strType);
        ::Microsoft::Xna::Framework::Vector2 selectTextSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(inputHelp);
        ::Microsoft::Xna::Framework::Vector2 selectPos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_menuRectangle).get_Right()) - (((selectTextSize).X + 2.0f) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), (static_cast<float>((this->_menuRectangle).get_Bottom()) - ((selectTextSize).Y * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, inputHelp, selectPos, ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Screens::MenuScreen::get__scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    if (::ProjectZ::Game1::UiPageManager->PageHasTooltips())
    {
        ::ProjectZ::InGame::Controls::CButtons button = (::ProjectZ::InGame::Controls::ControlHandler::get_ReverseSettingsLabels() ? ::ProjectZ::InGame::Controls::CButtons::X : ::ProjectZ::InGame::Controls::CButtons::Y);
        ::System::String* tooltipStr = __S(0);
        if ((::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Y)->Keys->get_Length() > 0)))
        {
            (tooltipStr = ::System::Obj_ToString(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Keys->at(0)));
        }
        if (((!::ProjectZ::InGame::Controls::ControlHandler::LastKeyboardDown) && (::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(::ProjectZ::InGame::Controls::CButtons::Y)->Buttons->get_Length() > 0)))
        {
            (tooltipStr = ::ProjectZ::InGame::Controls::ControlHandler::GetButtonName(::ProjectZ::InGame::Controls::ControlHandler::ButtonDictionary->get_Item(button)->Buttons->at(0)));
        }
        ::System::String* tooltipType = ::ProjectZ::Game1::LanguageManager->GetString(__S(3749), __S(38), false, false);
        ::System::String* tooltipHelp = ::System::String::Concat(::System::String::Concat(tooltipStr, __S(363)), tooltipType);
        ::Microsoft::Xna::Framework::Vector2 tooltipTextSize = ::ProjectZ::InGame::Graphics::DrawHelper::MeasureString(tooltipHelp);
        ::Microsoft::Xna::Framework::Vector2 tooltipPos = ::Microsoft::Xna::Framework::Vector2((static_cast<float>((this->_menuRectangle).X) + ((static_cast<float>((this->_menuRectangle).Width) - ((tooltipTextSize).X * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())) / 2.0f)), (static_cast<float>((this->_menuRectangle).get_Bottom()) - ((tooltipTextSize).Y * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())));
        ::ProjectZ::InGame::Graphics::DrawHelper::DrawString_SpriteBatch_s_Vector2_Color_f_Vector2_f_SpriteEffects_f(spriteBatch, tooltipHelp, tooltipPos, ::ProjectZ::InGame::Interface::InterfaceElement::MainTextColor, 0.0f, ::Microsoft::Xna::Framework::Vector2::get_Zero(), ::ProjectZ::InGame::Screens::MenuScreen::get__scale(), static_cast<::Microsoft::Xna::Framework::Graphics::SpriteEffects>(0), 0.0f);
    }
    spriteBatch->End();
}

auto ::ProjectZ::InGame::Screens::MenuScreen::DrawTop(::Microsoft::Xna::Framework::Graphics::SpriteBatch* spriteBatch) -> void {
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(::ProjectZ::Game1::get_GetMatrix())));
    spriteBatch->Draw(this->_sprBackground, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((-this->_posX)) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), static_cast<int32_t>((static_cast<float>((this->_menuRectangle).Y) - (static_cast<float>(this->_topBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), this->_backgroundWidth, static_cast<int32_t>((static_cast<float>(this->_topBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((static_cast<float>(this->_backgroundWidth) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), this->_topBar))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(this->_sprBackground, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((-this->_posX)) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), (this->_menuRectangle).get_Bottom(), this->_backgroundWidth, static_cast<int32_t>((static_cast<float>(this->_bottomBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, static_cast<int32_t>((static_cast<float>(this->_backgroundWidth) / ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), this->_bottomBar))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(this->_sprBackground, ::Microsoft::Xna::Framework::Rectangle(static_cast<int32_t>((static_cast<float>((this->_menuRectangle).X) - (static_cast<float>(this->_leftBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), (this->_menuRectangle).Y, static_cast<int32_t>((static_cast<float>(this->_leftBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), static_cast<int32_t>((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_leftBar, this->_menuHeight))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->Draw(this->_sprBackground, ::Microsoft::Xna::Framework::Rectangle((this->_menuRectangle).get_Right(), (this->_menuRectangle).Y, static_cast<int32_t>((static_cast<float>(this->_rightBar) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale())), static_cast<int32_t>((static_cast<float>(this->_menuHeight) * ::ProjectZ::InGame::Screens::MenuScreen::get__scale()))), ::System::Nullable<::Microsoft::Xna::Framework::Rectangle>((::Microsoft::Xna::Framework::Rectangle)(::Microsoft::Xna::Framework::Rectangle(0, 0, this->_rightBar, this->_menuHeight))), ::Microsoft::Xna::Framework::Color::get_White());
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), ::Microsoft::Xna::Framework::Graphics::SamplerState::PointWrap, static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>((::Microsoft::Xna::Framework::Matrix)(this->get__animationMatrix())));
    spriteBatch->End();
    spriteBatch->Begin(static_cast<::Microsoft::Xna::Framework::Graphics::SpriteSortMode>(0), static_cast<::Microsoft::Xna::Framework::Graphics::BlendState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::SamplerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::DepthStencilState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::RasterizerState*>(nullptr), static_cast<::Microsoft::Xna::Framework::Graphics::Effect*>(nullptr), ::System::Nullable<::Microsoft::Xna::Framework::Matrix>());
}

auto ::ProjectZ::InGame::Screens::MenuScreen::get__animationMatrix() -> ::Microsoft::Xna::Framework::Matrix {
    return (::ProjectZ::Game1::get_GetMatrix() * ::Microsoft::Xna::Framework::Matrix::CreateScale(static_cast<float>(::ProjectZ::Game1::UiScale)));
}

auto ::ProjectZ::InGame::Screens::MenuScreen::get__scale() -> float {
    return ::ProjectZ::Game1::UiPageManager->get_MenuScale();
}


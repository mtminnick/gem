/*
 * Copyright (c) 2022, Michael Minnick
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this
 *    list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright notice,
 *    this list of conditions and the following disclaimer in the documentation
 *    and/or other materials provided with the distribution.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS" AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED
 * WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE ARE
 * DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR
 * ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES
 * (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES;
 * LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND
 * ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS
 * SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 *
 * The views and conclusions contained in the software and documentation are those
 * of the authors and should not be interpreted as representing official policies,
 * either expressed or implied, of the FreeBSD Project.
 */

#pragma once

#include <string>
#include <vector>

bool ParseAddBlock(
    int argc,
    const std::vector<std::string>& argv,
    int& voice);

bool ParseSetRhythm(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    std::vector<int>& values);

bool ParseSetPitch(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    std::vector<int>& values);

bool ParseSetVelocity(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    std::vector<int>& values);

bool ParseSetInstrument(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    std::vector<int>& values);

bool ParseSetChord(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    std::vector<int>& values);

bool ParseSetAutostart(
    int argc,
    const std::vector<std::string>& argv,
    bool& enabled);

bool ParseSetMute(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    bool& mute);

bool ParseSetDuration(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& block,
    float& seconds,
    bool& loop);

bool ParseSetChannel(
    int argc,
    const std::vector<std::string>& argv,
    int& voice,
    int& channel);

bool ParseAudition(
    int argc,
    const std::vector<std::string>& argv,
    int& instrument,
    int& key);

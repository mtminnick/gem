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

#include <iostream>
#include <chrono>
#include <thread>
#include <string>
#include <cassert>
#include "test_midi.h"
#include "Gesture.h"
#include "Scheduler.h"
#include "generalmidi.h"
#include "Test.h"

constexpr int kDefaultVelocity = 0x7f;

void test_note_on_off()
{
    Test::Enter(__func__, "Should hear a single note.");

    auto& mout = MidiOut::Instance();

    const int channel = 0x1;
    const int key = 0x3c;
    const int velocity = kDefaultVelocity;

    // Send note-on
    mout.NoteOn(channel, key, velocity);

    // Wait a bit
    std::this_thread::sleep_for(std::chrono::seconds(2));

    // Send note-off
    mout.NoteOff(channel, key);

    Test::Exit();
}

void test_channels()
{
    Test::Enter(__func__, "Should hear the same note on each channel (channel 10 is Percussion).");

    auto& mout = MidiOut::Instance();

    const int key = 0x3c;
    const int velocity = kDefaultVelocity;

    // Channel numbers are 1 - 16
    // Channel 10 is percussion

    for (int i = 1; i < 17; i++) {
        std::cout << "Channel = " << i << "\n";

        // Send note-on
        mout.NoteOn(i, key, velocity);

        // Wait a bit
        std::this_thread::sleep_for(std::chrono::seconds(1));

        // Send note-off
        mout.NoteOff(i, key);

        //std::cout << "Enter for next: " << std::flush;
        //std::cin.get();
    }

    Test::Exit();
}

void test_program_change()
{
    Test::Enter(__func__, "Should hear a single note using the selected program (instrument).");

    auto& mout = MidiOut::Instance();

    const int channel = 1;
    const int key = 0x3c;
    const int velocity = kDefaultVelocity;

    // Channel numbers are 1 - 16
    // Channel 10 is percussion
    // Program numbers are 1 - 128

    int program{ 0 };
    while (true) {
        std::cout << "Enter program 1 through 128, 0 to quit: ";
        std::cin >> program;
        if (program < 1 || program > 128) {
            break;
        }
        std::cout << " Program = " << program << "\n";

        // Send program-change
        mout.ProgramChange(channel, program);

        // Send note-on
        mout.NoteOn(channel, key, velocity);

        // Wait a bit
        std::this_thread::sleep_for(std::chrono::seconds(2));

        // Send note-off
        mout.NoteOff(channel, key);
    }

    Test::Exit();
}

void test_polyphony()
{
    Test::Enter(__func__, "Should hear a long sustained note with 3 short notes on top; second time with same instrument on top.");

    auto& mout = MidiOut::Instance();

    int const chan1 = 1;
    int const chan2 = 2;
    int const prog1 = 53; // Choir Aahs
    int const prog2 = 1;  // Acoustic Grand Piano
    int const velocity = 127;// 0x45;
    int const long_key = 60;
    int const short_key1 = 58;
    int const short_key2 = 66;
    int const short_key3 = 71;

    //
    // Test polyphony using two channels
    //

    mout.ProgramChange(chan1, prog1);
    mout.ProgramChange(chan2, prog2);

    // Long note on chan1.
    mout.NoteOn(chan1, long_key, velocity);

    // Three short notes on chan2.
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    mout.NoteOn(chan2, short_key1, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan2, short_key1);
    mout.NoteOn(chan2, short_key2, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan2, short_key2);
    mout.NoteOn(chan2, short_key3, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan2, short_key3);

    // Turn off long note
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    mout.NoteOff(chan1, long_key);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    //
    // Test polyphony on a single channel
    //

    mout.ProgramChange(chan1, prog1);

    // Long note on chan1.
    mout.NoteOn(chan1, long_key, velocity);

    // Three short notes on chan1.
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    mout.NoteOn(chan1, short_key1, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan1, short_key1);
    mout.NoteOn(chan1, short_key2, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan1, short_key2);
    mout.NoteOn(chan1, short_key3, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(200));
    mout.NoteOff(chan1, short_key3);

    // Turn off long note
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    mout.NoteOff(chan1, long_key);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    Test::Exit();
}

void test_parameters()
{
    Test::Enter(__func__, "Should see parameter range warnings.");

    auto& mout = MidiOut::Instance();

    const int chan = 0;
    const int key = -1;
    const int velocity = 129;
    const int prog = 0;
    mout.ProgramChange(chan, prog);
    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    mout.NoteOff(chan, key);

    Test::Exit();
}

void test_performance()
{
    Test::Enter(__func__, "Two voices starting at the same time should sound like a single voice.");

    int const pb_total_time = 10000;

    Gesture rhythm = make_gesture(1000, -500, 500);
    Gesture pitch = make_gesture(c4, b4, a4);
    ParamBlock pb = make_param_block(pb_total_time, rhythm, pitch);
    Voice v1 = make_voice(pb);
    Voice v2 = make_voice(pb);

    Piece p = make_piece(v1, v2);

    Scheduler s;
    s.Play(p);

    Test::Exit();
}

void test_durations()
{
    Test::Enter(__func__, "Displays durations in milliseconds.");

    std::cout << "W H Q 8th 16th 32nd\n";
    std::cout << nW << " " << nH << " " << nQ << " " << n8 << " " << n16 << " " << n32 << "\n";
    std::cout << "Dots\n";
    std::cout << nWd << " " << nHd << " " << nQd << " " << n8d << " " << n16d << " " << n32d << "\n";
    std::cout << "Triplets\n";
    std::cout << nWt << " " << nHt << " " << nQt << " " << n8t << " " << n16t << " " << n32t << "\n";

    Test::Exit();
}

void test_velocity()
{
    Test::Enter(__func__, "Should hear velocity increasing in steps.");

    auto& mout = MidiOut::Instance();

    const int chan = 1;
    const int prog = 1;
    const int key = a4;
    const int step = 10;
    int velocity = step;
    mout.ProgramChange(chan, prog);

    while (velocity < 127) {
        mout.NoteOn(chan, key, velocity);
        std::cout << velocity << " ";
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        mout.NoteOff(chan, key);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        velocity += step;
    }
    std::cout << std::endl;

    Test::Exit();
}

// Pan support depends on instrument in soundfont; generally unreliable.
void test_pan()
{
    Test::Enter(__func__, "Should hear at least minimal panning.");

    auto& mout = MidiOut::Instance();

    const int chan = 1;
    const int prog = flute;
    const int key = c5;
    const int velocity = kDefaultVelocity;

    mout.ProgramChange(chan, prog);

    // Test pan change before note-on
    int pan{ 0 };    // full left
    mout.PanControlChange(chan, pan);
    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    mout.NoteOff(chan, key);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    pan = 127;  // full right
    mout.PanControlChange(chan, pan);
    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    mout.NoteOff(chan, key);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    pan = 64;   // middle
    mout.PanControlChange(chan, pan);
    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    mout.NoteOff(chan, key);
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));

    // todo: Test pan change during note-on

    Test::Exit();
}

// Works on some instruments (e.g. violin) and not others (e.g. flute)
void test_modwheel()
{
    Test::Enter(__func__, "Should hear violin vibrato during a note on and then applied before a note on.");

    auto& mout = MidiOut::Instance();

    const int chan = 1;
    const int prog = 41; // violin
    const int key = c5;
    const int velocity = kDefaultVelocity;
    const int mod = 127;

    mout.ProgramChange(chan, prog);

    // Apply controller change during note on.

    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(4000));

    // Apply controller change
    std::cout << "Mod Wheel " << mod << "\n";
    mout.ModWheelControlChange(chan, mod);
    std::this_thread::sleep_for(std::chrono::milliseconds(4000));

    mout.NoteOff(chan, key);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // Apply controller change before note on.

    std::cout << "Mod Wheel " << mod << "\n";
    mout.ModWheelControlChange(chan, mod);

    // Turn note on
    mout.NoteOn(chan, key, velocity);
    std::this_thread::sleep_for(std::chrono::milliseconds(4000));
    mout.NoteOff(chan, key);

    Test::Exit();
}

void test_percussion()
{
    Test::Enter(__func__, "Should hear a note for every instrument on the percussion channel.");

    auto& mout = MidiOut::Instance();

    const int chan = 10;
    const int velocity = 65;

    std::cout << "keys";

    for (int key = acoustic_bass_drum; key <= open_triangle; key++) {
        std::cout << " " << key;
        mout.NoteOn(chan, key, velocity);
        std::this_thread::sleep_for(std::chrono::milliseconds(1000));
        mout.NoteOff(chan, key);
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
    }

    std::cout << std::endl;
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    Test::Exit();
}

// Does not work with coolsoft virtual midi synth, and not required by GM
void test_sustain()
{
    Test::Enter(__func__, "Should hear notes sustained after notes off.");

    auto& mout = MidiOut::Instance();

    const int chan = 1;
    const int prog = 1; // piano
    const int key = c5;
    const int velocity = kDefaultVelocity;

    mout.ProgramChange(chan, prog);

    // Enable sustain
    mout.SustainOnControlChange(chan);
    std::cout << "Sustain On\n";

    mout.NoteOn(chan, key, velocity);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    mout.NoteOff(chan, key);
    std::cout << "Notes off, should be sustained\n";

    std::this_thread::sleep_for(std::chrono::milliseconds(4000));

    // Disable sustain
    mout.SustainOffControlChange(chan);
    std::cout << "Sustain Off\n";

    Test::Exit();
}

// Clever, but doesn't really have a slur effect because the note re-articulates.
// Has a "chording" effect, but only between adjacent notes.
void test_articulation()
{
    Test::Enter(__func__, "Should hear normal articulation first, then legato.");

    auto& mout = MidiOut::Instance();

    const int chan = 1;
    const int prog = 57;// 41; // violin
    const int velocity = kDefaultVelocity;
    const int num_keys = 4;
    const int keys[]{ 69, 71, 73, 75 };
    const int duration = 1000;
    assert(duration > 0);

    mout.ProgramChange(chan, prog);

    // Play with normal articulation
    for (int i = 0; i < num_keys; i++) {
        std::cout << "Note on: " << keys[i] << "\n";
        mout.NoteOn(chan, keys[i], velocity);
        std::this_thread::sleep_for(std::chrono::milliseconds(duration));
        std::cout << "Note off: " << keys[i] << "\n";
        mout.NoteOff(chan, keys[i]);
    }

    Test::Pause();

    const int delay = 200;
    assert(delay > 0);
    assert(delay < duration);

    // Play with legato articulation.
    for (int i = 0; i < num_keys; i++) {
        // Start the current note.
        std::cout << "Note on: " << keys[i] << "\n";
        mout.NoteOn(chan, keys[i], velocity);

        // Sleep until the previous note should end
        // (this is the overlap), unless this is the first note.
        if (i > 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(delay));

            // End the previous note.
            std::cout << "Note off: " << keys[i - 1] << "\n";
            mout.NoteOff(chan, keys[i - 1]);

            // Sleep for the rest of the current note's duration.
            std::this_thread::sleep_for(std::chrono::milliseconds(duration - delay));
        } else {
            // This is the first note, so sleep for the entire duration.
            std::this_thread::sleep_for(std::chrono::milliseconds(duration));
        }
    }

    // End the last note.
    if constexpr (num_keys > 0) {
        std::cout << "Note off: " << keys[num_keys - 1] << "\n";
        mout.NoteOff(chan, keys[num_keys - 1]);
    }

    Test::Exit();
}
#!/usr/bin/env python3
"""Fabrique les sons de la carte « Server Room » : python3 assets/sounds/server_room/generate.py

Tout est calcule ici, sans aucun enregistrement : rien a crediter.
Les boucles n'utilisent que des frequences entieres sur leur duree, elles se raccordent sans clic.
"""
import math
import os
import random
import struct
import wave

RATE = 22050
TAU = 2 * math.pi
HERE = os.path.dirname(os.path.abspath(__file__))


def silence(seconds):
    return [0.0] * int(RATE * seconds)


def add(track, sound, at=0.0, gain=1.0):
    """Ajoute un son a une piste ; ce qui depasse la fin revient au debut."""
    start = int(at * RATE)
    for i, value in enumerate(sound):
        track[(start + i) % len(track)] += value * gain


def decay(t, length, attack=0.004):
    return min(1.0, t / attack) * max(0.0, 1.0 - t / length) ** 2


def tone(freq, length, shape='sine', end=None, attack=0.004):
    """Note qui s'eteint ; elle glisse vers `end` si on le donne."""
    out, phase = [], 0.0
    for i in range(int(RATE * length)):
        t = i / RATE
        phase += (freq + ((end or freq) - freq) * t / length) / RATE
        p = phase % 1.0
        value = {'sine': math.sin(TAU * p), 'triangle': 4 * abs(p - 0.5) - 1,
                 'square': 0.6 if p < 0.5 else -0.6}[shape]
        out.append(value * decay(t, length, attack))
    return out


def noise(length, low, high, rng, envelope=None):
    """Souffle entre deux frequences : un passe-bas moins un autre."""
    a, b = (1 - math.exp(-TAU * f / RATE) for f in (high, low))
    fast = slow = 0.0
    out = []
    for i in range(int(RATE * length)):
        value = rng.uniform(-1, 1)
        fast += (value - fast) * a
        slow += (fast - slow) * b
        t = i / RATE
        out.append((fast - slow) * (envelope(t) if envelope else decay(t, length)))
    return out


def swell(length):
    return lambda t: math.sin(math.pi * min(1.0, t / length)) ** 2


def write(name, samples, peak):
    path = os.path.join(HERE, name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    loudest = max(1e-9, max(abs(s) for s in samples))
    data = struct.pack(f'<{len(samples)}h', *(int(s / loudest * peak * 32767) for s in samples))
    with wave.open(path, 'wb') as file:
        file.setnchannels(1)
        file.setsampwidth(2)
        file.setframerate(RATE)
        file.writeframes(data)


def fans(rng):
    """Salle des serveurs : ronflement du secteur, ventilateurs, disques, un bip au loin."""
    length = 8
    track = silence(length)
    partials = [(50, 0.5), (100, 0.9), (150, 0.25), (200, 0.3), (300, 0.12)]
    partials += [(rng.randrange(180 * length, 1400 * length) / length, 0.09) for _ in range(70)]
    for freq, gain in partials:
        shift, wobble = rng.random(), rng.choice((1, 2, 3)) / length
        for i in range(len(track)):
            t = i / RATE
            track[i] += gain * math.sin(TAU * (freq * t + shift)) * (0.85 + 0.15 * math.sin(TAU * (wobble * t + shift)))
    for start in (1.3, 5.1):
        for k in range(9):
            add(track, noise(0.012, 1500, 6000, rng), start + k * rng.uniform(0.045, 0.06), 1.6)
    add(track, tone(1318.5, 0.09), 3.4, 0.35)
    add(track, tone(1318.5, 0.09), 3.55, 0.35)
    return track


def note(name):
    return 440 * 2 ** (('C.D.EF.G.A.B'.index(name[0]) + name.count('#') - 9) / 12 + int(name[-1]) - 4)


def song(chords, melody, beat, lead):
    """Un accord par mesure en arpege, une basse, et la melodie : (temps, note)."""
    track = silence(len(chords) * 4 * beat)
    for bar, chord in enumerate(chords):
        root = note(chord[0])
        for k in range(8):
            add(track, tone(note(chord[k % len(chord)]) * 2, beat * 0.9, 'triangle'), (bar * 4 + k / 2) * beat, 0.30)
        add(track, tone(root / 2, beat * 1.9, 'triangle', attack=0.01), bar * 4 * beat, 0.7)
        add(track, tone(root / 2, beat * 1.4, 'triangle', attack=0.01), (bar * 4 + 2.5) * beat, 0.5)
    for when, name in melody:
        add(track, tone(note(name), beat * 1.6, lead, attack=0.01), when * beat, 0.38)
    return track


def menu_song():
    chords = [('A3', 'C4', 'E4', 'G4'), ('F3', 'A3', 'C4', 'E4'), ('C3', 'E3', 'G3', 'B3'), ('G3', 'B3', 'D4', 'F#4')]
    melody = [(0, 'E5'), (1.5, 'C5'), (2, 'D5'), (3, 'E5'), (4, 'A4'), (5.5, 'C5'), (6, 'E5'), (8, 'G5'), (9.5, 'E5'),
              (10, 'D5'), (11, 'C5'), (12, 'B4'), (13.5, 'D5'), (14, 'F#5'), (15, 'D5')]
    return song(chords, melody, 0.6, 'square')


def option_song():
    return song([('D3', 'F3', 'A3', 'C4'), ('C3', 'E3', 'G3', 'B3')], [(1, 'A4'), (2.5, 'C5'), (5, 'G4'), (6.5, 'B4')], 0.7, 'triangle')


def jingle(names, step, shape='square'):
    track = silence(step * len(names) + 0.4)
    for i, name in enumerate(names):
        add(track, tone(note(name), 0.35, shape), i * step)
    return track


def door(rng, opening):
    track = silence(0.9)
    add(track, noise(0.7, 500, 4000, rng, swell(0.7)), 0, 0.8)
    add(track, tone(90, 0.6, 'triangle', 190) if opening else tone(190, 0.6, 'triangle', 80), 0.05, 0.35)
    if not opening:
        add(track, tone(70, 0.2, end=40), 0.62, 1.2)
        add(track, noise(0.06, 200, 1500, rng), 0.62, 1.5)
    return track


def footstep(rng):
    track = silence(0.2)
    add(track, tone(rng.uniform(85, 115), 0.09, end=55), 0, 0.8)
    add(track, noise(0.05, 300, rng.uniform(1500, 2600), rng), 0.004, 1.4)
    add(track, tone(rng.uniform(420, 560), 0.12), 0.003, 0.10)
    return track


def bug_steps(rng):
    track = silence(1.1)
    for k in range(14):
        add(track, noise(0.02, 900, 5000, rng), 0.06 * k + rng.uniform(0, 0.02), rng.uniform(0.6, 1))
        add(track, tone(rng.uniform(1100, 1700), 0.02, 'square'), 0.06 * k, 0.12)
    return track


def bug_voice(rng):
    track = silence(0.9)
    for k in range(12):
        add(track, tone(rng.choice((110, 147, 220, 311, 466)), 0.07, 'square', rng.uniform(60, 500)), 0.065 * k)
    return track


def breath(rng, length):
    track = silence(length)
    add(track, noise(length * 0.4, 400, 2200, rng, swell(length * 0.4)), 0, 0.8)
    add(track, noise(length * 0.45, 200, 1300, rng, swell(length * 0.45)), length * 0.5)
    return track


def heart():
    track = silence(0.5)
    add(track, tone(62, 0.16, end=40), 0)
    add(track, tone(52, 0.18, end=34), 0.2, 0.7)
    return track


def power_down():
    track = silence(2.2)
    add(track, tone(330, 1.8, 'triangle', 40), 0)
    add(track, tone(165, 2.0, 'square', 28), 0, 0.35)
    for i, name in enumerate(('E4', 'C4', 'A3')):
        add(track, tone(note(name), 0.5, 'square'), 0.25 * i, 0.4)
    return track


def main():
    rng = random.Random(42)
    write('Env.wav', fans(rng), 0.22)
    write('Menu.wav', menu_song(), 0.45)
    write('Menu_option.wav', option_song(), 0.4)
    write('Menu_effect.wav', tone(660, 0.07, 'square', 880), 0.3)
    write('Menu_start_game.wav', jingle(('A4', 'C5', 'E5', 'A5'), 0.09), 0.45)
    write('Menu_exit.wav', jingle(('A5', 'E5', 'C5', 'A4'), 0.09), 0.45)
    write('Game_over.wav', power_down(), 0.6)
    write('door/Open_door.wav', door(rng, True), 0.5)
    write('door/Close_door.wav', door(rng, False), 0.55)
    write('mob/Mob_footsteps.wav', bug_steps(rng), 0.5)
    write('mob/Mob_voice.wav', bug_voice(rng), 0.8)
    for name, length in (('slow', 3.2), ('medium', 2.0), ('fast', 1.1)):
        write(f'player/Breating_{name}.wav', breath(rng, length), 0.35)
    write('player/Heart.wav', heart(), 0.7)
    write('player/Wall_collision.wav', footstep(rng), 0.5)
    for i in range(1, 9):
        write(f'player/footsteps/Player_footsteps_{i}.wav', footstep(rng), 0.35)


if __name__ == '__main__':
    main()

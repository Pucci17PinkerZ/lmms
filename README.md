<div align="center">
	<h1>
	<img src="https://raw.githubusercontent.com/LMMS/artwork/master/Icon%20%26%20Mimetypes/lmms-64x64.svg" alt="LMMS Logo"><br>LMMS
	</h1>
	<p>Cross-platform music production software</p>
	<p>
		<a href="https://lmms.io/">Website</a>
		⦁︎
		<a href="https://github.com/LMMS/lmms/releases">Releases</a>
		⦁︎
		<a href="https://github.com/LMMS/lmms/wiki">Developer wiki</a>
		⦁︎
		<a href="https://lmms.io/documentation">User manual</a>
		⦁︎
		<a href="https://lmms.io/showcase/">Showcase</a>
		⦁︎
		<a href="https://lmms.io/lsp/">Sharing platform</a>
	</p>
	<p>
		<a href="https://github.com/LMMS/lmms/actions/workflows/build.yml"><img src="https://github.com/LMMS/lmms/actions/workflows/build.yml/badge.svg" alt="Build status"></a>
		<a href="https://lmms.io/download"><img src="https://img.shields.io/github/release/LMMS/lmms.svg?maxAge=3600" 	alt="Latest stable release"></a>
		<a href="https://github.com/LMMS/lmms/releases"><img src="https://img.shields.io/github/downloads/LMMS/lmms/total.svg?maxAge=3600" alt="Overall downloads on Github"></a>
		<a href="https://discord.gg/3sc5su7"><img src="https://img.shields.io/badge/chat-on%20discord-7289DA.svg" alt="Join the chat at Discord"></a>
		<a href="https://www.transifex.com/lmms/lmms/"><img src="https://img.shields.io/badge/localise-on_transifex-green.svg"></a>
	</p>
</div>

> ## Fork "LMMS FL" — fl-v1.2.0
>
> Ce fork (branche `flstudio`) donne à LMMS un **look inspiré de FL Studio** et le
> rend **facile à personnaliser**. Le moteur audio n'est pas modifié.
>
> - **Panneaux façon VS Code** : navigateur, Pattern Editor, Piano Roll, Mixer ancrables,
>   flottants, en onglets ; 4 dispositions (HJKL, FL classique, Compose, Mix).
> - **[1] [2] [3] [4]** / `Alt+1..4`, **palette de commandes** `Ctrl+Tab`,
>   **raccourcis modifiables** (menu Settings). Guide : [doc/fork/GUIDE-HJKL.md](doc/fork/GUIDE-HJKL.md).
> - **Pattern Editor** façon Channel Rack (+ / −), pas arrondis, couleur par pattern.
> - **Piano Roll** contrasté + **panneau d'outils** façon FL (ciseaux compris).
> - **Navigateur en arbre**, jeu d'**icônes** SVG cohérent.
> - **Thème `flstudio`** : palette changeable à chaud, taille de l'interface,
>   styles de potards et faders. Guide couleurs : [doc/fork/GUIDE-LOOK.md](doc/fork/GUIDE-LOOK.md).
> - **Accueil** : choix de la disposition au premier lancement, **Astuces** (`F1`).
> - **v1.0 (manuel FL)** : mêmes gestes partout (`Alt+clic`, `Ctrl+T` + lettres `P B D T C E Z Y`),
>   Channel Rack complet (sélection, groupes, `F4` / `F2` / `Alt+C`), instrument ↔ mixer reliés,
>   catégorie Projet, `F8` / `F12`, My layout, réglages de thème A/B, haute visibilité.
> - **v1.1** : **Graph Editor** sous la piste (`Ctrl+K` : note, vélocité, pan, fine pitch, shift par pas,
>   gestes du manuel FL), menu du canal au clic droit, **8 vues du mixer** (Compact à Extra large + Alt,
>   effets sous les pistes), déplacer une piste (`Alt` / `Shift` + flèches, `Shift+molette`), 10 bugs de la v1.0 corrigés.
> - **v1.2** : Channel Rack comme FL (pas clic gauche / droit, sélecteur, menus du rack et du canal,
>   remplissage euclidien, `Ctrl+L`), menu **Patterns**. Ce qui reste : [doc/fork/RESTE-A-FAIRE.md](doc/fork/RESTE-A-FAIRE.md).
> - **Hint bar**, couleurs testées en daltonisme simulé, méthode UI
>   ([doc/fork/UI-METHOD.md](doc/fork/UI-METHOD.md)), démos musicales ([tools/music/](tools/music/README.md)).
>
> Activer le thème : Settings > LMMS settings > Paths > Theme -> `data/themes/flstudio/`.
> Historique : [CHANGELOG-FORK.md](CHANGELOG-FORK.md). Plan : [doc/fork/ROADMAP.md](doc/fork/ROADMAP.md).
> Référence de conception (manuel FL Studio résumé, règles R1-R13, suite) : [doc/fork/FL-REFERENCE.md](doc/fork/FL-REFERENCE.md).
> Panneaux : [Qt Advanced Docking System](https://github.com/githubuser0xFFFF/Qt-Advanced-Docking-System) (LGPL 2.1).
> Pas une copie de FL Studio (marque Image-Line) : l'esprit, pas le clone.

What is LMMS?
--------------

LMMS is an open-source cross-platform digital audio workstation designed for music production. It includes an advanced Piano Roll, Beat Sequencer, Song Editor, and Mixer for composing, arranging, and mixing music. It comes with 15+ synthesizer plugins by default, along with VST2 and SoundFont2 support.

Features
---------

* Song-Editor for arranging melodies, samples, patterns, and automation
* Pattern-Editor for creating beats and patterns
* An easy-to-use Piano-Roll for editing patterns and melodies
* A Mixer with unlimited mixer channels and arbitrary number of effects
* Many powerful instrument and effect-plugins out of the box
* Full user-defined track-based automation and computer-controlled automation sources
* Compatible with many standards such as SoundFont2, VST2 (instruments and effects), LADSPA, LV2, GUS Patches, and full MIDI support
* MIDI file importing and exporting

Building
---------

See [Compiling LMMS](https://github.com/LMMS/lmms/wiki/Compiling)

Join LMMS-development
----------------------

If you are interested in LMMS, its programming, artwork, testing, writing demo songs, (and improving this README...) or something like that, you're welcome to participate in the development of LMMS!

Information about what you can do and how can be found in the [wiki](https://github.com/LMMS/lmms/wiki).

Before coding a new big feature, please _always_ [file an issue](https://github.com/LMMS/lmms/issues/new) for your idea and suggestions about your feature and about the intended implementation on GitHub, or ask in one of the tech channels on Discord and wait for replies! Maybe there are different ideas, improvements, or hints, or maybe your feature is not welcome/needed at the moment.

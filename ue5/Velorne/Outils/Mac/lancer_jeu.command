#!/bin/bash
# Velorne (Mac) - lance le jeu seul, qualite MAXIMALE (Metal). Journal : Saved/Logs/Velorne.log
# Les reglages legers du projet (faits pour le ThinkPad) sont remplaces ici : resolution pleine, 60 images/s, ombres et effets rallumes.
# Si ca rame : lance plutot lancer_jeu_leger.command
cd "$(dirname "$0")"; source ./_commun.sh "$1"
"$EDITEUR" "$PROJET" -game -windowed -ResX=1600 -ResY=900 -nosplash -log \
  -ExecCmds="r.ScreenPercentage 100,t.MaxFPS 60,r.Shadow.CSM.MaxCascades 3,r.Shadow.MaxResolution 2048,r.SSR.Quality 2,r.AmbientOcclusionLevels 2,r.VolumetricFog 1,r.DefaultFeature.AmbientOcclusion 1,r.DefaultFeature.Bloom 1,r.AntiAliasingMethod 2,r.Streaming.PoolSize 2000,sg.TextureQuality 3,sg.EffectsQuality 3,sg.PostProcessQuality 3,sg.ViewDistanceQuality 3"

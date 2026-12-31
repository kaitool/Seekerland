"""Apply the Bern source update to a local project from 0bd5ffe0, 9e71e72e, 229daf3f, f7210ab1, 4fcfb681, e22b46c9, a80dd452, 319b3c6e, 3bc31767, e8c410e5, 4da3d6d9, 8d0457ba, 1bf5d3d4, 94532e3f, 1a8ae05b, 68eadd08, 32ad2e69, e6417934, 49154017, 77b19229, 66707b39, 0b33c4ae, 16df3c05, 14760d16 or c046d2ea.

Run with Python 3 from the installed Seekerland project root. No binary assets, maps,
Fab packages or saved games are replaced. Use --check for a read-only preflight.
Use --mac --reit-test to capture the venue and walk from Bahnhofplatz after launch.
Use --mac for a local, verified Mac app with a fresh cook. Set SL_BUILD_ONLY=1 to skip opening the app.
The previous app is kept under Builds for recovery.
Use --finish-mac [--check] to resume an interrupted Xcode copy without recooking.
Use --install-only to back up, apply and test without starting Unreal.
"""
import argparse
import hashlib
import os
import json
import re
import time
from pathlib import Path
import shutil
import subprocess
import sys
from tempfile import TemporaryDirectory, mkdtemp

# Each entry describes a single file in the public 0bd5ffe0 source tree
# and the corresponding file in this update. None denotes a new file.
FILES = {
    "Source/Seekerland/SLBernStreet.h": [
        "6ad913e3bddc3b509bc7c5e3624a4ecfdf32c9de550c599a252b565d5daab06e",
        "c6b8df04c469734f80da9114755569bb82f8ab87cbed0e4b7a3becfa0ad8bbcb"
    ],
    "Source/Seekerland/BernPreview.h": [
        "912c74f07ff483007609a099b17be51e0fc2b12d462e3ce882ab758980cc726a",
        "c1c4cd6779fe1db4dbff2ff4b36fd73c6abb12f95cf15e30b03c1aa0001bc127"
    ],
    "Source/Seekerland/SLWalkGuide.inl": [
        None,
        "ffca691324b36f8cd2b870af7c87529e1ba46ab8d86888d825017e2877d795b6"
    ],
    "Source/Seekerland/SLField.cpp": [
        "0fef59fc70fb7275bdcf61a4bd57d91dfbba2855e92f5ff87c9ba21516ae63d7",
        "3ffb259f5f300ee0066ee5c2a7842c7022690cfc6fe499c94fb6519de31fc4be"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "8662b7d5712afa23ae2182b4ee64fe014065c664ad4c7747e23261c3d8c93e0f",
        "64c47b9eb1cc39125daeb07bd3ff8a852e11cd2bea6bdcfec41d61db4473d122"
    ],
    "Tests/riverside_test.py": [
        "2756eb5633a087788da4a8910ac09f70bef2a8c745e108a75436cfbfc344553b",
        "a20c2c01c8dab60230c03ddd16e30a7170da091534842651d1bf680cd9c62633"
    ],
    "Source/Seekerland/SLBernMesh.h": [
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc",
        "d64a84392c1c53c8b06199fe411ad981e12559ae53c336247efad02aee1f8bbc"
    ],
    "Config/DefaultEditor.ini": [
        "6c0d674de824b904fbe116561e81f9e8821c03d6d392ddffc6d7b8ef42c16b0b",
        "508b3c0f2afa708db4f81307855d17bb3a4e165b17b5792b39576c0fd0a0fc6f"
    ],
    "Source/Seekerland/SLRunner.h": [
        "e9bfa6fc7a7b0eca42e46fb103b67e782eaae1977e9439118debbcb0b9912547",
        "2b61c35349505ebd9593877ab9ec0b12b8d27f40510c62652f8a8d7a85d0215e"
    ],
    "Source/Seekerland/Seekerland.Build.cs": [
        "ceba7a3ec197feba35eae94c4e8df42713d8589f584a490179621420bf0e078e",
        "04d9b92c86997adbec62105e2fde87a2d6f13c5144882d5ed089cee4c9619b09"
    ],
    "Seekerland.uproject": [
        "5c105b5c16b4f52efdd4569f4f18972bce379b52f95ab1181a6e439fd6e4db38",
        "afa054e9c06b838b7c6a35abcaa4b3155570286f1d976cd2609becad60a5b14e"
    ],
    "Content/Python/sl_art.py": [
        "7ecf60fa15dccfe1a92312ee58ab57c9259f8c3c8c6d4d32102739a857770bfc",
        "b202e44a678498fa4fd4b2555ce43df259e20c7cc509e37010e921dfecd3cb76"
    ],
    "Tools/studio.py": [
        "ea45603ca8ae3052b940762cb90c8c9acd8b59cc6fc100cb78705d207f7c5031",
        "cf4523f889bb672ec7466cbc25ff33b6ad25c008b60ef143580e22720247a7c6"
    ],
    "Source/Seekerland/SLBahnhofFassade.inl": [
        "2a65797ea6b63b0d992d6f9e2838b191f75e0e305507caab96577bbc89ef5af5",
        "2a65797ea6b63b0d992d6f9e2838b191f75e0e305507caab96577bbc89ef5af5"
    ],
    "Source/Seekerland/SLDampfGarten.inl": [
        "9f7288d395ada846d49dee48c2ed3be33d43d819422e9ac6bd97a9a03086c9e1",
        "9fa0f7f825c408604add09084b418ff2d764165c145326397e45ee19e49b1124"
    ],
    "Source/Seekerland/SLStepMotion.inl": [
        "449091366403101db1cca9181effe2c2a2306fc9d2e884d9215bfd5777a9a075",
        "d434c960cdfd73dc26d011e0917c6a5b3230480668d2b483448b8364e4386597"
    ],
    "Content/Python/sl_prepare_ground.py": [
        "070bc0cfa6cc7f40eb3b147eb4a08314fd9bf078d3dab73176c48655057b89ed",
        "50e0f31d7b1fc446adfd7b835cb07776cddba4d78b78637895c68e257945b30f"
    ],
    "Source/Seekerland/SLWelleDetail.inl": [
        "e669606755c6274b541d3203e7d63e3d7d051266ede890e8372ab26cb60660f4",
        "6b57551de9906fd2d152f54a68e1ae8289a5cf891074462e83e4f96638b0051a"
    ],
    "Source/Seekerland/SLKramDetails.inl": [
        "59076ca0af61c7d24a5013e14512e39a1271874fd0027ed4db2c01d4b8dd4a3b",
        "aa95fc8ef8d49b03a97f9d5bf3de1082fd3ffa180c882634ad0e8c7220a4ddd3"
    ],
    "Source/Seekerland/SLZytWest.inl": [
        "2b233b6a3149210e74b640c240943b4b22e8be3f84844d4dcc1d52931289fc64",
        "cbf6458bfe352f4068f0263f25d60d68626a9a86df0b15a5c6ff875a187a8ac2"
    ],
    "Source/Seekerland/SLHirschStop.inl": [
        "ff94f7dd2053911d054d41d9c8bd6e4cfaa5ff40f0d6e9e321b4077195e72a59",
        "bffad1eadcc9c841b7cdde23e6f838a8edac3c333900aeb919fbb4f81210aa4e"
    ],
    "Source/Seekerland/SLBaerenSeats.inl": [
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c",
        "fac11325f73e98523cacf71d5f8fa9488fe408957a50d00b520b4294133b913c"
    ],
    "Source/Seekerland/SLMillDetail.inl": [
        "38d3877c074c24d5a803b4a26a3d8990e3ee7d38c570135e3868632cadecf32b",
        "a11bd7851f4565b7b702cfcb07bd75fa1924b199dcbb55c19d5e8988e1da6b56"
    ],
    "Source/Seekerland/SLReitschule.inl": [
        "26e31f6440f7e0c0bc398725892ec759910196e0750e06dff3254ff4b3f664ad",
        "df66f8f72663c89705f950c1a3eedaebe00146392d84fa0ffe236b39a5eb0488"
    ],
    "Source/Seekerland/SLReitRoute.inl": [
        "980856635ac86409fc86e90739870d012401bedb8cfef3c1b996a1b0cf8a2021",
        "b46c75d915a7fa6f79f5da074abd281eb476becee33d3655b13907a3fa0d1dff"
    ],
    "Source/Seekerland/SLRide.inl": [
        "de2fcfb0e3664fab0c143738e95b7f8c5d83aa2e619e91bcc2660af2d3412d34",
        "0f11e1f7e11e8b1a24cb416a8170528a1444b16b9e6d1b9f58095caac6fb4e90"
    ],
    "Content/Python/sl_import_city_props.py": [
        "2ceb1277529d4c502abd8039bdc459e9d5b2bd5c288613e344cc632dde7254a7",
        "76eb1e77c796de2641cf9bcb6c7baee13b965c37db13ca908517be0a2a37d600"
    ],
    "Source/Seekerland/SLTownLife.inl": [
        "05b540a14148930dbfb28cbb16d401dfc562fbc850b9431d9a395268ca4d6aa4",
        "18a484612f8f407d6e39b71c6f09dbf0128ada54ed7d29ab96d2e529472874ec"
    ],
    "Source/Seekerland/SLReitProps.inl": [
        "c6c7b8c972246881ad16f64905c168d3790bc18fbcc7c262cf34a7fc286cffb3",
        "017a2eb711b435568607225a9ed17aa782c9ee16b68b84091074b57bb55a1349"
    ],
    "Source/Seekerland/SLQuartiere.inl": [
        "7bf16df7c6bf4a0302b14d9fb4aa1386380b7177acc727861c01735ba3efda25",
        "179cc76661ab5cd5dbe650febe547d1fa694c840224b4c09dc1aaf7ab4b3b8ee"
    ],
    "Source/Seekerland/SLFranzoesische.inl": [
        None,
        "ea5f4f70d655baf236f3d59a7c0a61fbd5126e42da4a8a2a74a405768f408236"
    ],
    "Source/Seekerland/SLLanggasse.inl": [
        None,
        "df66ecd9cfb47802b0245ade0cad69edcc7bebb1f226fe4e60cc34e647371435"
    ],
    "Source/Seekerland/SLOstblick.inl": [
        None,
        "7c16030156b58b11bf3225d6b94872e835cce37b6d2161057142bdff9e09d813"
    ],
    "Source/Seekerland/SLKaWeDe.inl": [
        None,
        "e338c0eeea019b0a1656bdfa957e29212a297f9002b59efd6f86b91038b2c547"
    ],
    "Source/Seekerland/SLProgr.inl": [
        None,
        "52aa111a31f988f4ac05c42922df9f0cc07b0702c12c5380998b5f0e5828b4e1"
    ],
    "Source/Seekerland/SLNydeggKirche.inl": [
        None,
        "73a8a7dc0e5dc88a41a6411e6018ed9228b32d02f025ba525c1c0677c0bc7cb0"
    ],
    "Source/Seekerland/SLMonbijouDetail.inl": [
        None,
        "3ea9ed42a5d17afbd96013577d70f391408631a6e8c3d9c03eb829a9854c2d7f"
    ],
    "Source/Seekerland/SLWallAge.inl": [
        None,
        "ab8771a83adf7bf557f7b3a54c70f8f38b8ba8377b701e85d4be114afd584135"
    ],
    "Source/Seekerland/SLSandrain.inl": [
        None,
        "77e87323d967e8d4df7bd12ad372b148faff4d398fee4a7491ad83062749114d"
    ],
    "Source/Seekerland/SLBrunnhof.inl": [
        None,
        "55fad7795ce6afbb3554e76ec8a4e3091e524ac7fae97ca22909e8476bcd7694"
    ],
    "Source/Seekerland/SLAltbau.inl": [
        None,
        "430119d6ad6bd77814787c6f225a4782baee2969bb107af2e759bd3d7eb6cad8"
    ],
    "Source/Seekerland/SLSchulhausKirchenfeld.inl": [
        None,
        "473c9cfcf9431aafbc1bb8e4b3b8b38da0ab17d6a9fb192998af4b215ab77255"
    ],
    "Source/Seekerland/SLVillaStucki.inl": [
        None,
        "e5cfd1afca47687348b132a864ded6c82e0df2e74bb91281d5ab71c780f014de"
    ],
    "Source/Seekerland/SLGasSkate.inl": [
        None,
        "59db52530174687b2f815f0908f1e3fa27604d009b716afdf68bdc9045028ad8"
    ],
    "Source/Seekerland/SLGaswerk.inl": [
        None,
        "c5dc249ebca4fe16f737b1d645e52789ca344bbe16fdc6cf57742783ad2b34ac"
    ],
    "Source/Seekerland/SLPetrus.inl": [
        None,
        "196b92ea70801a34854819076417827c43811f91c023b764d5021702ff6a9809"
    ],
    "Source/Seekerland/SLTierparkhaus.inl": [
        None,
        "741d617702099280cbbb95871af685e0b419c88d9b11ca5e29e3e06990ec250e"
    ],
    "Source/Seekerland/SLWildhain.inl": [
        None,
        "eda567aa0718e9bad0007301c55f660201e81c3ef824d339594cc1d977b9e895"
    ],
    "Source/Seekerland/SLGelateria.inl": [
        None,
        "f7eea40c0d8da69dbb5574fe2035f8dea70c16e88ef639429c9f69ae8d7e4b40"
    ],
    "Source/Seekerland/SLRyfflihof.inl": [
        None,
        "3e0ad862f9141195a381a3447c4174a4cef029644870bffd5211bb48c9152d1f"
    ],
    "Source/Seekerland/SLWeather.h": [
        "de36cdb574f3b72fd6ccd25f246d48b413209d5ff2e859d31a8aec6096f9e423",
        "c642f27d737bd155e1756b40bbacf4cad29c51045c4c8ad6f4850647bc097b89"
    ],
    "Source/Seekerland/SLSueder.inl": [
        None,
        "5760b142f8a463ec76a263ac4a52ff2f0f31ab983eb65a526dd85e6e776c947d"
    ],
    "Source/Seekerland/SLGurtenbahn.inl": [
        None,
        "ee9aa9fc2ad2a254bf8ffe78bfa1bc10ca6e1208dbd190afcf4807dad66dc082"
    ],
    "Source/Seekerland/SLRestaurantKirchenfeld.inl": [
        None,
        "a20aff8a3917fe6e56d6c0db94eacd1a9bcd79957068cdafcb9ee23372c2c4e3"
    ],
    "Source/Seekerland/SLAltenbergsteg.inl": [
        None,
        "394f16a4260b38e6af483ce4a9237e5428a0d2240824097e2e195d5886e97534"
    ],
    "Source/Seekerland/SLCampingEichholz.inl": [
        None,
        "c2135a3c3c9946434b3f011f3da6a3b18e41341167393f80897fbbe754d972c8"
    ],
    "Source/Seekerland/SLWeissenstein.inl": [
        None,
        "831222e14d31caf5c7bd1ec5128520a0d0406042adef598af74b69c1807120e6"
    ],
    "Source/Seekerland/SLWabernHaus.inl": [
        None,
        "59815c76488ab363861b65d9a967f55030e639576478e6528da865859e99eece"
    ],
    "Source/Seekerland/SLWabernBLS.inl": [
        None,
        "053b64c06455016cdf83a4c19c02f70ea54e1f11ba1bb8dc3c389e52163c3833"
    ],
    "Source/Seekerland/SLKocherLaube.inl": [
        None,
        "753b0399214795f9c2496abbf4739cbadbb92414e446385d46c55e14aeac767e"
    ],
    "Source/Seekerland/SLHeitereFahne.inl": [
        None,
        "310e536598d6069ba6db40cf5b879340ba56a1acc420f87f78fffd3273962286"
    ],
    "Source/Seekerland/SLRasterhof.inl": [
        None,
        "0290510d62bbfc014665f92937c4b173e283cc36d508240ffbc1b375d7e57f07"
    ],
    "Source/Seekerland/SLGrandPalais.inl": [
        None,
        "9e84cbe2c6abf81876f5eb3abf7916e475fe2049e30d1ca64416b6d81f2f5727"
    ],
    "Source/Seekerland/SLKocherWeiher.inl": [
        None,
        "a4dd964761f80a9ec19566a95c0c5b1e4f28936ca099fde424e98be88c68b3f8"
    ],
    "Source/Seekerland/SLWildhainLink.inl": [
        None,
        "d7d6908247b22b590f2fc8da445041a4dcc813a1137c8d50afd12bb8a0a0e96a"
    ],
    "Source/Seekerland/SLBahnhoefli.inl": [
        None,
        "cbb923478f2ef7e81b17cc374488379e37bc3fdbcca00410154b94fd27b57288"
    ],
    "Source/Seekerland/SLKunstmuseum.inl": [
        None,
        "2bf0c77d78597dbacd2689607042038949348890e1ef1c698294167a922a2780"
    ],
    "Source/Seekerland/SLGenerationentor.inl": [
        None,
        "15b9f38b88a5da6265f48998d7c9e36740755e1d557e8f63ea1d646dc1caba83"
    ],
    "Source/Seekerland/SLLaeuferbrunnen.inl": [
        None,
        "fa92429f4d5006ba195808711571927b4a8b5844fdf62c3dad141ce6770505f5"
    ],
    "Source/Seekerland/SLEigerpark.inl": [
        None,
        "dae8ae4e5158725c067845becd31631e7b12e834ebf87af4756ca94f935e2cca"
    ],
    "Source/Seekerland/SLDreifaltigkeit.inl": [
        None,
        "625da0201e44a8a5e271b5a962f3949b345153d5d82379bc1f68db21125054d1"
    ],
    "Source/Seekerland/SLCafeWander.inl": [
        None,
        "2b618bb45bd943aeb849c3bc980ce18eb059b7e99de0dc2e42b0dd5913284f9b"
    ],
    "Source/Seekerland/SLBellevue.inl": [
        None,
        "b5c644d2e2454b510a94736a437105b615e7c63c25f9020e228ae18086037616"
    ],
    "Source/Seekerland/SLKaffeehalle.inl": [
        None,
        "52099acf2c9a4d04681888b9f8f768e302c4a768e7f0cfc2810bddcf5acc6f64"
    ],
    "Source/Seekerland/SLZaehringer.inl": [
        None,
        "3c648dad255b64da54c850305fb26d4a5350bddc39cf7762c70f2990fe0a11ca"
    ],
    "Source/Seekerland/SLBundesarchiv.inl": [
        None,
        "9e95f95bfe40441d6745216178182bb4b3d458a018e8d721c8c918c491c53219"
    ],
    "Source/Seekerland/SLKloesterli.inl": [
        None,
        "8e97749642f750e2431f5f32454c5531301039e135a758aacd216d2151747d55"
    ],
    "Source/Seekerland/SLLandoltBlock.inl": [
        None,
        "eb3db83b483cfde4499778ed8707932c2a91bc61360d374e69dcf5517e4d8e4b"
    ],
    "Source/Seekerland/SLTychGelaender.inl": [
        None,
        "bcd89e5d91725706185fcc1c38e975b022aad8f13ca8f44962b4b3901fed5098"
    ],
    "Source/Seekerland/SLSchifflaube.inl": [
        None,
        "e1a08adc77abffb0f09eae05b8828174b1da02d97bc7201fde0b733e382f31d6"
    ],
    "Source/Seekerland/SLKraftwerkMatte.inl": [
        None,
        "66a2dbc34f10187d355c8ae13b677c7490c8f21f6b53cbd68fe508e66fc0838c"
    ],
    "Source/Seekerland/SLSitemWest.inl": [
        None,
        "b6c114bcedcc646785dfb9c525b21382fefa7cea1627e95d93054feeafc5a983"
    ],
    "Source/Seekerland/SLMatteSchule.inl": [
        None,
        "5b4ba1fc4004974a5c60281cd2c24a9405e9d8d0142d18b6e0a440588ce6de01"
    ],
    "Source/Seekerland/SLSpital34.inl": [
        None,
        "97edde8d72de196f5118e1821dfc0843f7c4fab8a1b4bd8797fea8eef574956d"
    ],
    "Source/Seekerland/SLFalkenplatz.inl": [
        None,
        "fe5411983be9a199cfaa8a978bdc4a4f60ae1f25d855993eddb61b315cf08fed"
    ],
    "Source/Seekerland/SLMatteTurnhalle.inl": [
        None,
        "ef4e5cada2e9f1427be0eb0c78a2e8d04db5d97efee48e201aa4512b0a96d98f"
    ],
    "Source/Seekerland/SLBrunngasse.inl": [
        None,
        "7175bba593fbd65f40c0ed1c1deab822e78af42dd7ce0e3ad00b2265e04cb5bb"
    ],
    "Source/Seekerland/SLGymKirchenfeld.inl": [
        None,
        "7b209f5ff12bb2b61e1d5aa0ca3499ba4b6e3c2b8d4842464d5f88aaaa9ff5c2"
    ],
    "Source/Seekerland/SLBuchhandlung.inl": [
        None,
        "c1545e3267a43edfc5c0fc9e6944851dce1513445b7f09a1fea39ba49820ebe3"
    ],
    "Source/Seekerland/SLKinoRex.inl": [
        None,
        "3a553f1b53dc621c6f9d856ed0f7945b50777af0a1567616de93210ea8881b42"
    ],
    "Source/Seekerland/SLDampfNord.inl": [
        None,
        "e644856354fe4ad3caa51d0df5c80d61a1ff6e5bc23f551487feb2e6d69521fb"
    ],
    "Source/Seekerland/SLPeleMele.inl": [
        None,
        "3dc54698e3525dfee620e6eb25ac8e42d9a1e42a97e16f7ab209ff95fbbbab26"
    ],
    "Source/Seekerland/SLSchanzentreppe.inl": [
        None,
        "1cd01345e993402106834e45953aa2f71f3c73f1fce5937da48151a79f4bba74"
    ],
    "Source/Seekerland/SLSulgenbach.inl": [
        None,
        "069e7b886c52fa0f3448fca91be1094d0cefce27f26ee8aad560e8276c76a079"
    ],
    "Source/Seekerland/SLEigerPassage.inl": [
        None,
        "ac825a805ad4ac29b35434203f905de3b76a9859931cc4d17c1dad23b866c62f"
    ],
    "Source/Seekerland/SLWaldbrunnen.inl": [
        None,
        "b753723429b5dd2ed976028fcdc042ea3036de7b06b62696d113dd289bc005b7"
    ],
    "Source/Seekerland/SLEigerNord.inl": [
        None,
        "637b611b5f8fd1923237e73bdca9874fff64bdaf9e9499c001d0dbd7335fc77c"
    ],
    "Source/Seekerland/SLWerdt.inl": [
        None,
        "295a073ed3fb13f8b20d6c54d2a2368667106a9d0a1084025b38ad111bca06de"
    ],
    "Source/Seekerland/SLSuedOrtskern.inl": [
        None,
        "924ac31e91142283e2eddb71601102aa4d5d751c4171653e5c8a0fe779fe2dae"
    ],
    "Source/Seekerland/SLPassageLokal.inl": [
        None,
        "144edb2f3707d30e7257971ee3eb7edb2ad586829c871ea1ae14631a648a91cd"
    ],
    "Source/Seekerland/SLKornhausFoyer.inl": [
        None,
        "c4929236a60befaaa6938edd007b1859c9e2c4407b73cabbe2053fca5c504243"
    ],
    "Source/Seekerland/SLMatteGasse.inl": [
        None,
        "3779390bc1cbede3c15a2fd05b193e2a015576b2b27dce3daf2d61fe14e52685"
    ],
    "Source/Seekerland/SLTramCab.inl": [
        None,
        "9ec20f31d021fce52214e6e262fa1c598b6e8729dabd6fa40f2430f14d005542"
    ],
    "Tests/driving_test.py": [
        None,
        "3af65491d3678c5afe07fd0e77c299e604f5e8abe4eda935dc003cf788e9761e"
    ],
    "Source/Seekerland/SLTramService.inl": [
        None,
        "8b4cfa8ee1b1c37e43a458f8032fa9bb00d92003628073fffc44cd3efd3083f8"
    ],
    "Source/Seekerland/SLTramMuseum.inl": [
        None,
        "d320b16d88732c0a4676dd16495ae59aef2232839fb3f79aa16b7756eab1d052"
    ],
    "Source/Seekerland/SLTramRide.inl": [
        None,
        "97975f04a7e5937296a066994f25fecb46ab454d64783214f67c93554d138302"
    ],
    "Tests/tram_museum_test.py": [
        None,
        "e95e4fa5fdf7fd0b56b64b851843a65d01ee848b80da71dccc9d2961bf074f97"
    ],
    "Tests/town_life_test.py": [
        None,
        "6a0a781d56d3edb354f48d30b7127c65908add79cbdf5b91a6d5f88ba02f2898"
    ],
    "Source/Seekerland/SLHaslerMarkt.inl": [
        None,
        "0a85d24609876697c9f35b937f1fb28d357142987f5e18b9f7f9837a125c0390"
    ],
    "Source/Seekerland/SLMuseumVisit.inl": [
        None,
        "323808f0e3a19230b1c22d086aed1bb2ed0180b1e2a97aad615fcb0a07e06be9"
    ],
    "Source/Seekerland/SLInselExit.inl": [
        None,
        "8bd63d88527b561671e883d956b1bc5f20744c3db5e0b8bc6a97d3b419e6f263"
    ],
    "Source/Seekerland/SLRecovery.inl": [
        None,
        "2b676dd8577030617a0ccf4899005b812940b4abcb083cc69f83449efe616c09"
    ],
    "Source/Seekerland/SLBus.inl": [
        None,
        "be0c9df05fd849d76b0c442e3b668d43ba314d5bbb32bfb5ab2fd56d922bbddb"
    ],
    "Tests/lauben_test.py": [
        None,
        "1e5c83d2bd2563aa297db298f9d41c8d87aa880466bf3f29488910cbd4aa1ef1"
    ],
    "Tests/matte_access_test.py": [
        None,
        "a12b33e563a685919459649622ac9888dbfa65ab038a9002ca27580babfdb49a"
    ],
    "Tests/walks_test.py": [
        None,
        "6978275609d009cdab88ab0c8b5a2b1d9ee329c4ae71bc78ace471d1f45eb1b9"
    ],
    "Tests/welle_access_test.py": [
        None,
        "e3f8541a09d679563638892971fc7746accda1f93a9e89437d3dcfd697116062"
    ],
    "Tests/sulgenau_test.py": [
        None,
        "54f96cf2b759d1cd380ebc25187a70d2cb3811626a63595becbbc58f5bcd3828"
    ],
    "Tests/bus_test.py": [
        None,
        "634c20cd8dec7b3a05b3c74bd859e8fdc46ebfa86d6fba8cb9852d9af6efbb2e"
    ],
    "Source/Seekerland/SLStreetEncounter.inl": [
        None,
        "2a964b2bd26b7945209f2a4003142c90a4595b945041e4717375f03018415533"
    ],
    "Source/Seekerland/SLGleisLink.inl": [
        None,
        "9b4a6db8bfd58e0dc74c4b3f46bfd31662ec3e7f9829c252492f46ce8a9f76f7"
    ],
    "Source/Seekerland/SLGleisKnoten.inl": [
        None,
        "776306ad060928be9b2b14186cec7ac4c1c550c47a110cdae87ace349edc02e7"
    ],
    "Tests/track_test.py": [
        None,
        "73e45bae36d903e8c86e4a2fb8a0c7e84f379576b459fa2c90fd3a6e0f1c1ff3"
    ],
    "Tests/finish_test.py": [
        None,
        "04fe6270b9a7fd6beb703ac44b87e633d9457a4a82656f9183638bf45d80da43"
    ],
    "Source/Seekerland/SLAutomation.cpp": [
        "eaceb6c3ebf4ada10aff91b49cbaa41d4b8fb21586a9a972d8fa1a5164749e8a",
        "f4e3013b92a5d97b3419f56e85b46dbbb2f86e91521b3e5ab8308d9f4d957dbc"
    ],
    "Source/Seekerland/Seekerland.cpp": [
        "c3c9d10822dc43153cb0479b53932cd983e790248d122dfd23995c853cdec241",
        "c2a64efa011bd9b95dca7a189bffec8fa704004c4628a0e5065e5e57476130cb"
    ],
    "Tests/phototour_test.py": [
        None,
        "67724582ba883bfb37a0bbd040b6064462770b63ecd4d1fc5c90e5b1e0e9fde5"
    ],
    "Tests/region_stream_test.py": [
        None,
        "032366d88d8f3cee4f2a4b354cd31c64085cfc987823cd1fe27f20ffaf04f6c8"
    ],
    "Tests/runtime_test.py": [
        None,
        "57089e13ec5b694aa00263c48ffe409584a831cb7ee27662c3cd0a0cffbaf599"
    ],
    "Tests/street_detail_test.py": [
        None,
        "0d96ad777ce8908823585acbca8a90546403dd6cefea0fab5a8251cae138b5f3"
    ],
    "Source/Seekerland/SLBahnhofWeg.inl": [
        None,
        "1a4741432f5808916ae70eafddad123e82a16b51d92f41b5b9a2d0500afe48bd"
    ],
    "Tests/station_shell_test.py": [
        None,
        "3e0bd6f6a278da84fc9c053c5d8836edc4f19a368a8e78ede0bd4f7b2752645e"
    ],
    "Tests/station_walk_test.py": [
        None,
        "baf394dbaadf1c00e6c32627127d8488cb0cf4394035025e74a97424549cb347"
    ],
    "Tests/wander_detail_test.py": [
        None,
        "28cc4f59aff38832031ec130247cb5a0addc5760774b363f79737602225c3807"
    ],
    "Source/Seekerland/SLField.h": [
        "faa0b3e877197f4ded97e7dd29015b88a2ba697506e4845c6cf249a851a9748a",
        "f1fbafac211fc0987c6fbb55fe2a06b1b01e1f198ab81d804c6391288570db6f"
    ],
    "Tests/passage_walk_test.py": [
        None,
        "59fde648052a1ca52cc99b689995f9473ec7f52756dba1769010ef431fe5cbe5"
    ],
    "Tests/werdt_detail_test.py": [
        None,
        "0e3312b59f45a998cf60b8f8e3d7b4a13f86e3d17f1843df21696f5851a61860"
    ],
    "Tests/altstadt_detail_test.py": [
        None,
        "9e2c74a60581f404c33948286cc16ca7408521e321da5b6aab7367e00ffbde57"
    ],
    "Source/Seekerland/SLMarktgasse.inl": [
        None,
        "edf08babf3543b10b8e40fcc21a9d34c8e1615dc4e1aa4fedc700bed428e9286"
    ],
    "Tests/bern_frame_test.py": [
        None,
        "dad543ef29d054b77312bab96154323a2e8f7d9da3086facb458a9664bf3044b"
    ],
    "Tests/marktgasse_test.py": [
        None,
        "7809fb7069e0abc1931640d4f8e617612d75a7ce00272a4424a84c1db12c5ae2"
    ],
    "Tests/oev_camera_test.py": [
        None,
        "4e2783d14b5b696cb461b13be3c659771148b338319af0a0e5702820ae8d068a"
    ],
    "Tests/reit_performance_test.py": [
        None,
        "8739a3658d308e175cce0e685bb18cec6bc25c3df96f32a7953e768708ca6b5a"
    ],
    "Tests/station_platform_test.py": [
        None,
        "308ba8f0ec994f9c9ded8da3590b89f97a6200adc261617c6cc868b99bd2f7d5"
    ],
    "Source/Seekerland/SLCabinTrial.inl": [
        None,
        "6e22507b8bdc68b17081ad84285dad2948bd2098464cbc6becbe7a64ee0e1cac"
    ],
    "Source/Seekerland/SLDriveDynamics.inl": [
        None,
        "ca34ede355dc4c2f05b067c8b5dd06e69fe46d41fa9e6224b7ef855686fc570f"
    ],
    "Source/Seekerland/SLDriveTrial.inl": [
        None,
        "947589b8bd116143cad1de072a642fca06b3362bbed3841738c13f4ddde5a1aa"
    ],
    "Source/Seekerland/SLStreetRoutes.inl": [
        None,
        "f895142fcad196497fd53b4b63a848886d185030df08c1fb93322d80c56f1a7d"
    ],
    "Source/Seekerland/SLStreetTrial.inl": [
        None,
        "b4a4fe61b2780553e703758f786bcac930cba3fa666684afe3470576e19a458a"
    ],
    "Tests/drive_dynamics_test.py": [
        None,
        "d1a2ae1c90ece5d444aa63dfd9cc6b3d8afdf61b0c186b256986b5d95022b577"
    ],
    "Tests/fleet_test.py": [
        None,
        "3f8c558769e7ffee6ffd91e6e278cd85d5677f0740ea5c657b3f762689e6a094"
    ],
    "Tests/hud_test.py": [
        None,
        "ea47b545c77d052585bfbdaa4f1f3997f3bb3ab684fdcf6cb593fbf80d7fe7b7"
    ],
    "Tests/oev_speed_test.py": [
        None,
        "5ce22c155d10804b24ec3f5a07622147b0196b084837ca45b07d88001fd0b881"
    ],
    "Tests/roll_test.py": [
        None,
        "98d19d1e89f762218cb00b15619e8fb65a36784e07f06bbcdf9972bf5c3dc3b7"
    ],
    "Tests/street_routes_test.py": [
        None,
        "552556005743610621eb13bda9aae5ad635d50f6429d03fc220aa5a59dbe7752"
    ],
    "Source/Seekerland/SLBahnhofNord.inl": [
        None,
        "5fad8427c79da9fe1253f1c92038c6c5967414408ae4568b54f1fa0bf8a2a972"
    ],
    "Tests/encounter_ai_test.py": [
        None,
        "6f5d7f83080acc545179b28ab39e60f66f62f1a87451fb59ea6ee8304abfcefd"
    ],
    "Tests/melee_camera_test.py": [
        None,
        "0ad5af25e1888121152c2ad9934d79ee614a804282fab95c9eb519a996ce0f81"
    ],
    "Tests/region_perf_test.py": [
        None,
        "932ebb3c9974f0f4dd8fb87c5b87c923e34181b09444940b1d233d98c6ef9c44"
    ],
    "Tests/station_north_test.py": [
        None,
        "8a2b6c62fe2913ba7922389b47299497e89d2b0485d7a7aa213a6f748b0787e5"
    ],
    "Tests/traffic_grid_test.py": [
        None,
        "8f7ad8a59fcbea0209d65f220121a150770293ee824b68433369173adaaafeb1"
    ],
    "Source/Seekerland/SLNationalbibliothek.inl": [
        None,
        "f8648e0e667c02b2914bae8ee9bc64c972c0726857f2ebf7de1493d380dc60df"
    ],
    "Source/Seekerland/SLQuartierPark.inl": [
        None,
        "97c5186d76e8e47bfb8a59a10c4ef8db709afbe927bb7a2efbb4767c03fc6ee9"
    ],
    "Tests/nationalbibliothek_test.py": [
        None,
        "c077e4b28624a498ffc3c09a2ba0647c538288dda78774e4ff6c086a833b644d"
    ],
    "Tests/quartier_park_test.py": [
        None,
        "3ef3508d0acac9b3d22b0b0750e694429b15a4ef3341d1792bb6370b59edfbb9"
    ],
    "Source/Seekerland/SLFlora.inl": [
        None,
        "c9caabcb457a4b27a97d9261a119d5c88677e2622ad7ade1bffc4d03dcd105ae"
    ],
    "Source/Seekerland/SLWeihergasse.inl": [
        None,
        "5112a406d3ed239695c5525ecb669b877875a7bad7a873f2cfc849ce2c91e230"
    ],
    "Tests/flora_test.py": [
        None,
        "a8e4be2fb4d4c8f998ad1aefb5df2778a21541e4b472b9f3ac21af03809b87f9"
    ],
    "Tests/weihergasse_test.py": [
        None,
        "987c6c032c792579e8ad015059ad780bed5b9cb1aa6e45884fa4bee61c0cd71a"
    ],
    "Config/DefaultInput.ini": [
        "dae48803b483b7fb67328350f7a0110547cda3c9e2b2895c06d4a260142b9721",
        "e69fcfd1483a446043d53128c90fc95ac07f7a115daa51b5f5d24aadd5b5f020"
    ],
    "Source/Seekerland/SLAisle.inl": [
        None,
        "46fab431342a799bbf4545741b36cbaf625516c441492d526b3f8b1af2c640c4"
    ],
    "Source/Seekerland/SLBahnhofhalle.inl": [
        None,
        "991c766ff93a9a6e2ed67a5cdd13c692c7c1c78ab71db9e04544fab2f8c43634"
    ],
    "Source/Seekerland/SLBrickwork.inl": [
        None,
        "eae35c0ded989b03a3f60a264b5cf4b55fdf75ece40af3494e45bf9c6c6a3347"
    ],
    "Source/Seekerland/SLBrueckenband.inl": [
        None,
        "3c0c5467ba0cc223ceec3d967f1bbcbd65eb881d1fbfa8d3ca706347e7d8c4c3"
    ],
    "Source/Seekerland/SLPerrondetail.inl": [
        None,
        "716776a59fa1c650117ca44dcde1efcd0f66b89a3b3e9f0e5aedd767c05524ef"
    ],
    "Source/Seekerland/SLRoadTrial.inl": [
        None,
        "3d7dac7abc96b3f92574fde114b1dfd4d9ae6904b26e25cdd8630f4f081983a4"
    ],
    "Source/Seekerland/SLRoadTrim.inl": [
        None,
        "4d29606bfe8980af87dcb1f6bb6a7e4610e916f4149fcfb14699c2c50bda2d60"
    ],
    "Source/Seekerland/SLWardrobe.inl": [
        None,
        "725abb7a5c5358e2c62e7976898cf5f946f99e482258bbbef939aa4221fb08f9"
    ],
    "Tests/first_response_test.py": [
        None,
        "1eed537bb448ebeef065fcdc44cc33ac4a1cd8bce746b97f79016618af80b8bc"
    ],
    "Tests/station_hall_test.py": [
        None,
        "8ceccd8632f9fdcd710c4bf646cb9e63a0a1b12b51c56db3537c53b0d3acb51b"
    ],
    "Tests/street_atmosphere_test.py": [
        None,
        "3c0cff5dedfdfc368e1b636a8f8757181ae86c3f3af44b21f9f1635fe7d5e141"
    ],
    "Content/Python/sl_fab_rigs.py": [
        None,
        "99eb72a43dc03cba13cabc095bc5de95d2c9c3afa501e097d3253a1ca797f03e"
    ],
    "Source/Seekerland/SLAutomotive.inl": [
        None,
        "9d8121693306a649c099f02217cb348a0ae062ead3c0b1cccf3d3977d01986ca"
    ],
    "Source/Seekerland/SLDriftEffects.inl": [
        None,
        "4f9aa82022156ad371ee3b12edeb1a5352ae9b2166f6864ed57f8ec021b0fe3a"
    ],
    "Source/Seekerland/SLFab.h": [
        None,
        "8dd94900fb1f7754e6f74b8769ea03595102b76581763c8ed721aa978f2d9970"
    ],
    "Source/Seekerland/SLAltstadtFenster.inl": [
        None,
        "cd544aee90dabfed9ef0dd89593b5c4a949b07bcc7d40d950f83addaeee515d7"
    ],
    "Source/Seekerland/SLChaosCar.cpp": [
        None,
        "64a732ad65a1af295834f28903b56c59606c57610d735650a9d38833155005b7"
    ],
    "Source/Seekerland/SLChaosCar.h": [
        None,
        "397a1c727e8bcc62bd9e61c679d4ec22d9de151b6c98760961e88e716ca3f3fa"
    ],
    "Source/Seekerland/SLChaosRide.inl": [
        None,
        "a07534e250a4c3c16f3308765332a2e09163c664879ddd4cd75011c0ca3f34cd"
    ],
    "Source/Seekerland/SLChaosTraffic.inl": [
        None,
        "ad5517e37805ea540dddd12ddc05820435d797465ba3b5085b8370c8058898e4"
    ],
    "Source/Seekerland/SLChaosTrial.inl": [
        None,
        "68c81fef6bd441ff60f4d6fe79adfbec88ff65c10a485cd67c2b661cb2d37676"
    ],
    "Tests/chaos_traffic_test.py": [
        None,
        "6f5a6a1267e26b54da074286f99ae279b31d27366c6d18c8cdb5357faaff05b0"
    ],
    "Tests/chaos_vehicles_test.py": [
        None,
        "56e2601822758bf0fbeea19b9e0ffd27a01fbd006408444ece9375521b5f8dd5"
    ],
    "Tests/fab_altstadt_test.py": [
        None,
        "7fb273af4bc4f97edc71f945bf43ad972210e53871914caae9214e1af8cf97d1"
    ],
    "Tests/fab_stadtleben_test.py": [
        None,
        "fff32eea96ced63174340aa5c2dcecdfe38ef4db52f57c11e54eda3b4f4e5bad"
    ],
    "Tests/fab_weiher_test.py": [
        None,
        "e9ff411da2573135da33a7c28215788858e1dd8c0ca7de80f5960485acc68a35"
    ],
    "Source/Seekerland/SLEichholzUfer.inl": [
        None,
        "cf3fb676bbfd935c9701dd62f811b187ffb1a0e6e178ccdfb22d1833f3a2ec18"
    ],
    "Source/Seekerland/SLStreetSafety.inl": [
        None,
        "be2a8e127604389095c45c8568280f15636fb1127e2ab4972f69a4f447ee9c1f"
    ],
    "Source/Seekerland/SLUniHoefe.inl": [
        None,
        "23efa22c25372e19b4ceb22ec79bb70376fdc36b7b1f0e783252cf2721f32874"
    ],
    "Tests/bern_nord_fab_test.py": [
        None,
        "d44272a58a14eeac128bcaf58088c92f9cecdd630ce57c4555ee5cb858f132d6"
    ],
    "Tests/bern_sued_fab_test.py": [
        None,
        "1aa74732b883b0c5b5ebec786a6b8dbbe092ca9dcf46dec472e93075c3a85453"
    ],
    "Tests/chaos_handling_test.py": [
        None,
        "6f2e1ac5b790c463c7dde2d5975238ba626d2e686a35f3c99a2c05802f426097"
    ],
    "Tests/npc_city_test.py": [
        None,
        "6ffe3af8db3468ea44c094498226d37bcb49e7922667eb43838dd917d1565b8d"
    ],
    "Source/Seekerland/SLBlastTrial.inl": [
        None,
        "a78edf2b0270cc756e21b0099bc6c53045c7edbfd40985e5ad6f4d2d7a7ec8c6"
    ],
    "Source/Seekerland/SLCarBlast.inl": [
        None,
        "8b77e42b2dd0c084c4a258f0d021b443b5ad8874768607877b0ef5aefd45d7e6"
    ],
    "Source/Seekerland/SLMeleeTrial.inl": [
        None,
        "6f8d04414a322fd3151998adc9e1cf3981384db3e219a47ecf478ee834b47884"
    ],
    "Source/Seekerland/SLStrikeArc.inl": [
        None,
        "e6ea9875f892a755e506e25af4cfe96c27904422a13f9f8006fbfbc24fb9cb32"
    ],
    "Tests/explosion_recovery_test.py": [
        None,
        "851100e79e0b2cbba1d5c8715301eacdeaf3c574f92abe9056b9b43b713e49d0"
    ],
    "Tests/melee_contact_test.py": [
        None,
        "2daf1343bd76e6bcaab95aa3e0fa993192d106c9261f2e12598cb3a56e78b7f5"
    ],
    "Tests/melee_trial_test.py": [
        None,
        "a29f9aec237389a77060e06a155f1986f43aeaf3dea7dbf51fbf5cf13d782701"
    ],
    "Tests/vehicle_blast_test.py": [
        None,
        "e6bc4a84bcc11d36fac9997b45ca4f4617366430bf022092f4fc4fd5e9fcb07a"
    ],
    "Config/DefaultDeviceProfiles.ini": [
        "5733bb94536fcf4facdee8b48b51816336ac69bdf0f240c4a896bb07d7acb9bd",
        "376beb8d0e0a6a1220913e908081d23c5f9dcd09c9a605bdc36c2e5fc3cd231f"
    ],
    "Config/DefaultEngine.ini": [
        "36933834ce8a6db0e79c036c71c4551e272edfd368c0b90daa6ecac2a0d01543",
        "76492f8c541da8c452b6c2886a608a52167ec07244eb3a7b40ca9269195a04cb"
    ],
    "Source/Seekerland/SeekerAtmosphere.h": [
        "74cfb23d5462b5b83d4c59daede78a661869effbb2abdc6a638709aac9893ddb",
        "dc61e6d4838e615977995959cb60a61dde3f2c635bb7b6d4e9175c1f21e1b554"
    ],
    "Source/Seekerland/SLGrass.inl": [
        None,
        "cbd46d1bf72ae17fc825220d971feab0c1f5492ffe11736e9e4e044a75780b99"
    ],
    "Tests/grass_finish_test.py": [
        None,
        "af2077599ac16a8659da1c2ff78f724c985601d5fe2229ed2f11bd8bd60e3cd1"
    ],
    "Tests/interior_finish_test.py": [
        None,
        "89b5217b99fa8f92473ef643577d2ed01d17dfb2e5d2ca9fba7a8e87cd08167d"
    ],
    "Tests/lighting_finish_test.py": [
        None,
        "ddd309a6c353a94b9dbec939d9e6393e437e753798ceb825cee5b50955de491c"
    ],
    "Tests/surface_finish_test.py": [
        None,
        "7d46ad030ce58090d091250395c90d4e7601b238d979cc12f027d59d3029195a"
    ]
}
# Also accept each previous published digest so upgrades can skip releases.
INTERMEDIATE = {
    "Source/Seekerland/SLKramDetails.inl": [
        "28140fdcdb8ef17eaeb34103178e9886878c442456a12554def6c95874645243",
        "e03a1f6d2daabc7e166eb32ba1185b4878844c3cd0d0d2fa6622771348c43fa3"
    ],
    "Source/Seekerland/SLWelleDetail.inl": [
        "db8ccc05eb3877ca9ad36b6f883f11543edf951cf3f7ae9baaa7e5fe8c2a9256",
        "07e54885bb3f9784112d19739c068ae5f4a1c2c722340ae998def4aa31f069e2",
        "f3daf3f96546d954a4fbb4a0bd390bc5c9d24dc2f03e581eb79b1436ca6b2e2e"
    ],
    "Source/Seekerland/SLCafeWander.inl": [
        "c327f88e42df314c0fff62a2975ae620cf0dee5bed5e1c5f5337968baed6248d",
        "a5667784f8ae3d411121cc96ed4bd57595eabcaabad874e88d3a66f12d446eb6",
        "7bd7d759aab758f1db259d8d55b520b5c85e1e320313d43a82939f084f52b5d0",
        "ce1bc4d832e0680749970add95e48b6764c1558a56d3e3cf55ed6694b3148a41",
        "1ec852c6fe985b73c8eff6dd34b9a50e2d76458c4836e3fa59af85397d9725cc"
    ],
    "Source/Seekerland/SLBus.inl": [
        "71bb0e74c5496d47e344e3fa9ede148bd6de7fd49108b6eae1ae0a049f7af614",
        "2554c969ceabea1c5a53b086b28114a803e5fafb3145883a5daa6b3324ccccbe",
        "d305a820559607b1b371ad9787cf21052761305896e28b69082188e65f6ac136",
        "8128bbc0dc171415391015c2eab5d62249dc4d0f63a2b0a5ee88dabd30b4cfe8"
    ],
    "Source/Seekerland/SLBernStreet.h": [
        "c9567612416dbfa64a7f344628829c29306f64957c86be57d59949da62f2fc37",
        "31453474a4e1d30442a3c1c94dfce6330663113530bbd81d74fdf06decc331f4",
        "c81c4c04094231c0bbc9eaa9cc1e627327046c73bca0708dea960c4d75e35c56",
        "d9d414fcee21fe46a283245b442be73c4fc7edd75e785a5776e6ab379c23511f",
        "f593922d9923d666991eb1091df76f8b7e82504cc2860ef3b03111af2da6eff9",
        "71662bb17bf5fde235f11abdb05abc1b431e8481ed30fc55eb627e783e6cb58b",
        "3de76a77be8c4fd14accbbd182005239bf27e60862a3cfdbc82b57217c8b88c7",
        "1477a7ff823ca2cff1db31cd79bc8cc917c9c631b89a9a862a2e35d0d3c23a83",
        "7ddd24e59fdb403fe2f891a84e2b3dcf9a53492028029da23f313bdc7c4f5977",
        "76b4575145e479c84fda09eff090f1828287f4cbc187fb7b3334104fffc7ebce",
        "09e9ccafb04f394a71a59d0663ee60a79cbf6c7c50e63fde7ba7e7d7d50de3ab",
        "b71a540ba6cf6072439bf95efb515ad1d24fea1f761959f5eedbb7bd9452c675",
        "2ecceed37fbfb327eae729120bf69394289c382e9becfbfb9eff94bb17f7340a",
        "784abca6c778c30cf50eab5028042cd5546f1d624119ed1e2278c32cca28a566",
        "facada3782fd35a3e90677d482e1e2f9d4a0103b026770249404a3a31960d2d1",
        "46a0de7d13b2d85e610da0049a8fbc8a0f3fea9e59a3d9f3330911de29f96755",
        "e3a4cd3ddda3104f9065438afe8d463fea95ff6d7b45aa17f01271d6f5f97b56",
        "d339655a866a128e9701b9a4de3bc64861d843103d6606fc263a9418692feecf",
        "341f60beff4612686be589b3d31e4e3f0c41ccc0996d9d6e48f3fc0a11d19f6b",
        "2a6539f2649622cfb75e89de3c4b915dba65f77f3a9256e67bfd7b6634f8b1c3",
        "b82d7d7950baaf13b1a0e36f8ed3460708dcf9c85a9acc4bd739134bff9b074f",
        "9fb06c96051d9fd8014de90c584d7f91c72907e9175c46723f39cf5c7b2eab43",
        "7c17cc70369703afa51883a598d329f52fd1f074571de0d3f04a662f497ce1d3",
        "c267947dbd9247498ecb88ac17d9a69953ec3b8bd69121277ad5575fff94af3c",
        "907f938d092c4703446acd6bc1f89172740eb9e0fd151456c31b8422e09893f1",
        "c9eb3335eebc3bf0f65e3731d3f715e6155bae74bb27533c022f03fdd08ff67a",
        "5b4532fcbe315e917449499ef02c174efd17c714fc3cc3d12a8a3e0618267d7e",
        "5ce742f5ef22ec88c4a372d5f513d2ee008eb5ae8532ed8c6ee0d4737b278f23",
        "a7562cfb47fb40c6cf749008076b83a88689047c991f764c35e919fefd6ccdbb",
        "c70ed83d6482486323a27342a53e8a0ba875d66b2e6cdbb93e07645a5d80e12d"
    ],
    "Source/Seekerland/SLField.cpp": [
        "19049306de0a026963463798287c33689f338728db1f6f52c748713b34acf969",
        "2eba2ae258805615cf04c270f478104191913e9d90e936a1aa83280d78df43fd",
        "5d3c26b0255e24fab765b08b801b8cde8c0acb6fec4ae933679e4fed3b0a4c12",
        "8cb293220c1fb87d7fa56cabaf0083d4171154ca0f5922ec5436528e45ba6da5",
        "b03f79e0becf361a57b1585ee2394c640b331af6190254065ca6bcd48c2e11c0",
        "5d87c8ef4ffa2b3e91e332fd85cbd95b621857414a1d3fa143d9fca324be75c7",
        "70080825a366ae82e3f7edc7df6fd309c474ba706529a9b5c4922b716f6b309f",
        "74831b8d33f160323438d46893e0e0ed27aad4e7da06b3abd82b8ccee149709c",
        "089534824914ccede0a2cad5fc47ca4ec3ebc44c6d28d34005315c3a0d5a551f",
        "1b228357e5bc12572073384557796c530e69f5e18e62dad2b5ab0d85bf8dbfe2",
        "629e0e90215ccb813a0f2c2f710f00b60fbe220139ec64075611b52252271e09",
        "ae90c07cf7a4802e3c269b44800466ecee2e776f9c9fb4c66d8354d8f8b73234",
        "803e209bb27517c89d9d04ec63d3ad4de4f4f727e6f00bdae8e94b93812a3fe9",
        "7651334d002500e32870710ce2070cc403d662a4de1ce6b2de196889f24a8147",
        "2a082eb31f5e7e75fb3b357e05fe52279f2019e38b4752e40f3dd49c9a9d3f14",
        "200737b6d0298597cefbfd582511bbb4e968400ee3966807225c6696fbeaa8bb",
        "c1c18aaadac8ebd22db32b59b85846346ee702b9ffd318b506ecc4c2306482d8",
        "c9692b7fc39c6143fa0608600435c32d9d1a27057ca88d593b187e29eed87580",
        "1e3f5ab95fd55d29b12e368a1b7b46520c67a1265964573edad8ef0b238206ba",
        "f75464afc4c12642b0d35f963e80ef954a1f42135599fffef6ac1975edc718d7",
        "2d5bb05f13fb312923084fae681c5e8768e953dd9cdbf1c24db43695274d2aab",
        "11ffb49732181f1c582c46e0f7751657c505171755b719ddf36f7da567ae8756",
        "05e485e6fbdc7661635e47a4116fb760ff3b10cfa64d1b6b30b25694e84ceb22",
        "3c92d82ea410899d9af6f36e8f9f466da78a1f336b08fda4b3dd727fbf150332",
        "6852783c924df8165c22b4bd39a2416ccc1a25ffe4b257c37045f9f81102e166",
        "ed5288b562e04430511ee7afbcd3c22da810efd109a68f31e6ef48da965c7bac",
        "aa873624f7aa077b36bf6090e7d7bf47e4f9bfa578d4a95a7ec1c79fb9978631",
        "8ef0b739163cab0522b367a6be007f5fe12da0965de1970dc7903b44aca8c8b7",
        "636a1314d621d98c68f0a2d47633331b69b8c1df799263db5cbd490b391979ea",
        "35950f8eacebe8bbc68087aa40fa0fce2a8a3bf370dddacd842ceb04061ecfcb",
        "95a64efb3a1d864fff8f85950660a89228b025c54c7c0009991ce91b50d7019e",
        "e7be42287fab013ba83a1c76ab7cc8a5611ed52f67e86b1c086c86fb9f016251",
        "7f30361432034809aac69fc8d67752800a01bf0ad9d9ee089ea07f5f36499623",
        "1ace720888cd411cf2a28bf5a3bae71c3833b5d24cdf5d85685a4bbb8d1c6071",
        "b65bbae1ed5f05db89011b7817c44a3812e05cafaca5299517904efbdc2c9f18",
        "1cedad5ade14956ac35eb110e23a537f83864554bc740938f6d4c4a8358ba879",
        "0f959137d4ba306cd6780897dcc4c68348b8d59f14e79d4659a7154383a10aa5",
        "5626b613c24877cac4d5666c75e70f5523c52e0a4a04c34e50c5ba1df43f0a15"
    ],
    "Tests/riverside_test.py": [
        "0bd8af80129aa5d2c8e57ba5ced1e67e820ed35006cfd509f5af8e59bceadd0f",
        "ffc2975fcdc40aeaf284ab4df8cbb79f3f4c380895003d71754ac94ad424672f",
        "777ce937fe99da534a76e1351ce3dece8ceb6e825485cc952283b7053342c8dc",
        "e6f0fbf675575305f81f61250b5c0e98bd1a44018f66f2b74e5c35056cea7fe2",
        "52d41a27f9413f0fc759395281e236ba1f8c23bac055bf3b20732a5d5380a91e",
        "1cd08b1c3def83bd5f64b75e69cf4d321f5ff24d298be773f7ea1fa43e7242d4",
        "47b0726e7ddcbab7bdbfd7e4f0c0ac2305c2fca2614e669c706c8ef0ce64357e",
        "a474481071b5d39307354904dcbe644d523168bb61cb3b712271c64892b93e31",
        "58d7067babcc1e27e7b2e81e3dcc34ffff1a76f2a607691b80f8951868bde0bc",
        "9da1a78ee38c5d114df06928bfe0d51c37161d9605ffd3bcab6d8c8b3f283cf0",
        "a55ef8340b65371138e883f35566d5e39467cea1f040d059acf17dfbca28a4e8",
        "07fe2b15c42dce4f642a137ebc3819da4d62093f9f1404456a7938f11592cc1d",
        "d266c4317eac3383f11e3421a0d8a4dfafafc912324eb6345037fae2f7ec3918",
        "e1ebac05825ff90b5345406c591c06e7d8863e3a6b769774d03d5c8254eec0f4",
        "e1b33b2263919b0a17b0707316303ae3b0631e969b058c3d75f9973e15a5f872",
        "20c67e5a5fc2d771f116a951adcd541f23729217a1b9afc5659004b1297d4a53",
        "4f79a1081e8332291aac35ad5c7e5ea7ab05f66f6941b74c12d52a724851ea77",
        "9e3a2c54e3fc9bb21ceaf53d105094fd283b9b48e356a3fdabd948b8f9a136ad",
        "455ec354b4b6f7485b71260d981bd813d124040f3fa288095f6a3f37fa5e9127",
        "dac64fae4d0d744091d901fd1d7f221333234130519c0acf660e1aec5527ea14",
        "f541e8a73e98ed217295fef283d26ebd28cc9de4b2cdf7568e5df74da157c8e9",
        "13dfd8e073836dfd8a50465f02626859efea846e17dbd4a1ed85e6cf12b54478",
        "fdbe4dae50427c6c9ca6846905aed79459b944491e000c750ef11d848c962223",
        "bd4919a2b638529402d01d2dffb71587c1ea815119ec65d95e373b57cf0b0a0c",
        "e8a5514dc40094969323304a1f1cc4ac5b901a95a1b841793d808258a43747ed",
        "83190f4487358015bf09843341c2754e8a5c69810e81e66432c9e1859dd9dfd3",
        "e31b5fa2b6942cceef7f79f1c12acdd745c368fee4f39515a4a3a6a471503809",
        "0724490c124fa5ef5e2a5e9c89eadf033ed0154ea0569fb3f556b9af564293d0",
        "5138b7f2999655a0367d43fe9acba9a3c30ef8c4b50553cb9ae86ceb2e1aa591",
        "e9245f5e0dc7f9b883647bc131358c163fb9db997400908ca46bbccc46744598",
        "2541443b3a1dc996bde9af55b89bef28efd437082efd2f524b9ee56b8de89817",
        "95b2116819f104c787943626e8abc300a1f327cc10d6b41a871f8d4f2ba676ed",
        "575e26c0ddef2d742b06a25ffacbcf7327bb35eb7a160e4256c785143540eaf7"
    ],
    "Source/Seekerland/SLReitschule.inl": [
        "8eeba8a8d0651eba58cf3a4b5e75e6c12257aa328ff6b9eefd97da74a3eef29b",
        "ffdb90ba2c3be7fc460c880706dd12557057fd22873014973ef7088a10ed830e",
        "7da91ac818a2f8ca1a4fe07fb44e0b5f2b4490df4f296b14483e45bb2572bf7d",
        "d08ebecb621eb2bf85c94ec93be580ca934aa58c8be4f6785c17631dc6d5863e",
        "83728c168d2c506b833e66702c51dded29149a919247c9d8e8398a5e7067cb11",
        "9a60815ee3b03f7e5a1ef06d5ba2a953c7b68df46f6dc66aed8d52fec929badd"
    ],
    "Source/Seekerland/SLTownLife.inl": [
        "7fab7bc2b548f8972fa1015814704ef98f879e51d483d0e34426283cc3c24186",
        "21913f2103ce112dad6d26d9217bf74f30d91553e2afe142f99e7fb1ccd1ae97",
        "7567d017fe292266dd89bf150b0ad7e8853a8c7b2c49f23eb606477e1b238b02",
        "2bd3fd3f19a0ab1ab2bf3732b772dc45b4e2ac745badc53bf2de0300c218281c",
        "fcb3b2087c6b49d8c0a89a3727dc9912e6ed1d6e807115ace3de970cc31ad865",
        "6e4abe736f15c80bd59826d485d786dc803155194dda76fcb8c7b0d93c7b70df",
        "8baf0c7b976714d9b5152029b336a1657036b7181ceecf3d6cad00e39bc8516f",
        "aac1fff645b1c2a4bd8747f3f6bc04f8e8e9dcdb5e000284bb64a3847461dc8f",
        "e7234a55a77c762864e8cf2769ac19c1e47d0bf052d6024da1f2a9acc670eb3c",
        "91bc04aba1cde505e4b54a1d39ec34166d7473171d4750660ec4b2cfdf72daef",
        "ce10fae449e7adae4e81946e95e729dce478b53e2eacd47e52c9cd56d0d410ca",
        "c2798a29fc92b21655fe291e1130cc3b94181529960619eccc9818d075ce3430",
        "f79cbc1eede83952a867ddba225aef94ba8de2c361a339922d7adae67d877097",
        "0b7aa1676e01cff2f5cfe3465bf262bf100b9789615c3dcdc83db3ab34b5b4d9",
        "b977039a577d02b0fc762fdf1fe3ab493e06f100736d98ccc9b647b7bc999f4c",
        "c46a432d0facd4fb2eddfd0e2229570faba084547ac312f5da3859c49c1d98b5",
        "e3c8f5449db8ec62e4a1036270aece79b7c1bf2959363eea50452e580cfa45fe",
        "7872b91d2e23bc225493759ae43ab2bc4468d87525b833f1cd21253d9f897597",
        "8c037ec90abc5604f6ab5ad509fe268030c59816c2c0132e0f4dcd93b7ccf025",
        "3d4d985ebd5a83a445e56195c3deabbaa7b407df802d42817a17ccbc4b7c55df",
        "9a6dca583727c570fbe9bce36e9e27d880b1aedf164d26f2ec93825ef071f907",
        "90d1d91c681389d23e93083b0a1b77c8c1580b9e0e6c99e10418026c4a41bddc",
        "e0491d5319650109e7842fe438bd953809cd9cba4fb3a56e182c18cd33648a02"
    ],
    "Source/Seekerland/SLReitRoute.inl": [
        "0cab07aa33d0db6175ff0d1280d3dcea3931888d9e3e55c1f1ad8941d3a84a5f",
        "c20f01fcb6a840029506dd987209d4b892697f05514cdd00e65cfb352220f17f",
        "422e69dc082b9b83e5e4328d2c0e723af7f9cbd91850221f369608b30a953c4c",
        "695c449c8ad680171e2c0f6c91c8865709a2cf67de0f517875e6b16fbbddad30",
        "b46d452875c7ebc9dace297cc1c4aaaaf1dcfdc1afa526f4bef5e287f41fa443",
        "ab6056d0b8be646ffffdb30b885bdafaa54ffd3453b808dce2e146451be01555",
        "a4b3c12891dba1450e2a729fa51d06471c0e6e1f747d30f86a5816c49fd634a4",
        "04064129e7fdf63c14505c33079a5d720d1fbfc01f5f93cc1ceff9b184237d71",
        "4fb2fbefd382b01f653737c9e1e90df8958750b2c8d791f6c773d39df0743310",
        "66173ac99a9269a23ada664dacd3ae8f271b16b29c70b37a038b816c011a3073",
        "a086d1a70c7dffba97bacf926c8fb774ed887e3ce47c7b340cc63ffaea04c00b",
        "3bec2bb9aaffb4e147f6175b3641e3684d251ea115bc680771a9fed9930e7a73",
        "c8e59fa637efa5589c84df0de97624ae36faf84203fec3bd4ada68afba7ffb2e",
        "af5d7e8d7b1563059092378d495023424271abaecfed1313a88b823f8fe0046d",
        "90188cd44dbed515e67ce55b021bbc14d9c85bc482512ff501e1594783fa3b95",
        "5facfcfdf5f0b8605e7bc562e734fd62452530f8e4ca342d1f068dd196ebb1c9",
        "7975480d404a46dba2165b76557e70bb3bf4aec0065854cdfead00f3bff60625",
        "fd1145cc59b4f40bae461dcd88fea9a8f0feb430b1b36a5a8a8518efd2e50555",
        "a48a75fb3451b31510da57f01bafa7b2fd8dbfa10bb4ff16853671d316570d53",
        "c0bae7514d2b358771567281b64ddc8d6ea440d6e4803ef3efe83c428e7e90b3",
        "b751fd0a45849d3a041c8650881465c4aa714043d74f9946c1e2ad83ee519c7c",
        "53b5fd333f5cd578cf1a6a1ccfa6d36c8388d283f885448d0a679aee2677d7f4",
        "3cf8853e2c6b54347332b6dbdfd2388872711d394b32716c6a011020a86c2381",
        "e9b1323a9be9064c0b85f766d40c7008fe2e37e2d4817c4ca6fd0918233c52a3",
        "56ef035ca72455a0c5015f141608c44ee1af58e2e8e8d6d394091f6cdd9ebf44",
        "f36dcb00bcf253b07e7a374eb41e668377a7cd4bafbebebe5e208c528b708ae4",
        "0c038743e431f45f93133baff5e5df5432e3c6c3e22231ccc92dcfdf06e2a7aa"
    ],
    "Content/Python/sl_art.py": [
        "d719448d7a7b6706606626da9581bb984c0de0ca1aaabbf206e46592f25a60de",
        "243db56b618bbdbdb65dce48c4e588e2b395b68a6e576563c25390a8382e31e1",
        "224912f82c5a8f99e0b17421fa31c214e906b986198d2618dcdfa54805e2128c",
        "7afcb6c17a66110d90afbd7d8af8cb97d94c2cd13ae2cd2fe7cc022f3657b348",
        "5d3838db37528331a0834a9a5e531903b65a536f4be60e266b22ea48e8384d5c",
        "f375b5cf06b573481c52ab82038d934808e0d7ff85c2014f4144903fd7c9e7d4",
        "0a560f464156c8675347d803fd97d9d0c460c8a4ea2eea07ae96cad71cb119ba",
        "2fc7f71d99132dbd383624e482c90a56ef384035e071694cfe18413a316ae97f",
        "26b2eacc20776d87b2686765f4ad0409cdfe101a8996e8b51db330deee430d2c",
        "a337285abb5776d1aa6ba6ab1fed1b21f86465f46bbbe1304c27b72db7beb5a9",
        "d4388195c3251946f61dfe9ac82e3e3916571e4df37ec144de5dabc6f56528fe"
    ],
    "Content/Python/sl_prepare_ground.py": [
        "7163858a0e0c184d4a3a6b6885b746c530f35cf9168c8a84ea7d93b345547d63",
        "6c7e6a6081a784975afca73a3aea34a4e1cef5189eafe18e192951ba5085ed7a",
        "d5d902e1e069dd463d834f4d519bd415061971b110cb33ca39d9d3d11e63e3d5",
        "cdc437b8b04d766448c575bdd257036ad975a896a148cf947577de57f9b58d7c",
        "7db87bc5e840426f8610e5e56024b9efde452d7c90e0d7056b0457aec34180aa",
        "c8ed648d1e7a0ca1c05449c8c7d6d93a2ffc458582700462081e03ce9cc8b253",
        "05fc1bd8a8caf4d9fd1ecd974975b7a594a00750611fe98b8434c3c79ca0dec2",
        "9ba1088f73ba6685d60cb3edacfcc2aa7514f07304584ba424f3a8b3e59d4f45",
        "b9957b9af092beada8511291e64188d340a4b7f8d3a8f7b13ec62655ce99e879",
        "f6583b3a223df55ecdfccf8b14e6542fe8639fbb0cb1fd0ce32cbea5225734da",
        "07eb9a86ee0a9482001d6185a648336eebcde56c85c951c3b27d79add42dad63"
    ],
    "Tools/studio.py": [
        "28f170604e4a802169d1edb7382866b8b99c7543de4acf85d94472569cd0ceb3",
        "d84d5d9ab9c36658f27bf6d0f09dd5eedeef8d0ae93d3ba1abf4a45a2ccf1cf2",
        "590f2d5da3d6bb2323857e018eed791aacb8453659e63da81af59afb87c78654",
        "7fb510a9cdf756025236ddafadc969fd458ba9f700a3f07af227b72db396dae9",
        "5bd990225f74b36a46e284f19cb8daf4fd1d294cce3460102792d6818f82b975",
        "f7506ed8863f928f0a717775ac5bd8bcacaf34f3d6f976f2c4f0ab1ff7c9dc7b",
        "c2e1bb76a39e062ce9f89a171bd9bac621430344c677513c6ed770f57cafc712",
        "c6240289006fe620e1c7a3993c0058e1da09c0af78bfb35ed2cad281a3f1a0eb",
        "f737d5e3780db1c6e7601998697ac73c69c7b1cd4beb18746eb76a00c4aeb6f3",
        "2e1f4e9a0621c84cc09e43ebf9f178c9b8ecd1d416314d4cda0e59578aa44b3f",
        "90bacb23353c4bef7d9a5d4c0952c32d7bd78a9d581510676344217ed83aeb12"
    ],
    "Config/DefaultEditor.ini": [
        "84c5591f9184d31fb5cec61f32c42799312e18c438b8cbb521abf322b71ce5d7",
        "538497c7990a43cc23acb116df8fdeb2a288ef2a52d8b6d8ba87f9fdf3263376",
        "7ac634c22d3e1522f5435690a9bea9a873a7da4b1cb2419cd78292069474ad6a",
        "20a2a6f3fc8b4c86ad12200aabbae1331bafe56c8e088bdbd3311fe44ba88f0e",
        "2e9ea1b5bbd617d0b7667ad1f1f61449ea825cdc07bf0da9ef26d5c6aa425905",
        "4de8b5c9392ce2c6191c8ceef22a1154346f165cb65711b2622d44d34b58f510",
        "a79106e1700ae9100daf022c85b811d1310081930c4675e1b0fbf0d6da5baecd",
        "fd5fca44448db5066ab6d6ff479f436da5b3d7966258371398a935960cc184f1",
        "76e14acc2630b6cb870709d3092675a7699d3546b30fb2b8e4289c3d73c2d8a1",
        "fbc4d4d11b10db18145ddf74c6393e4719bc7bfd301781c8d8d7d1eb85c10277",
        "ad69120dd08e1b37c4db8b27e39e351d2000b92c644e71dc9eb0f0df1490f794",
        "9f178957985f3516753817e5ea44886a069f792d2451eb445a9f76d97244851e",
        "1254d644807d746e2f5a7b724ddf6cd454aba636e076fbfd6c94d78c4198dbe5",
        "40467fc378a4bd97aa5fd3363e346ef6feb9e19fb6f089133d6932140e1b06d7",
        "93e6a1f863ea598cbc941afd5e4d604c9d64834fb3ed0fb0ff3fa9ef7710a432",
        "fc57aba8757ab0a0af43c52cf7704e51730fd71b783da2acd5b73ecb1837c979",
        "e4f0fbd2b012f67d7679386b430b98404ce685763959fe2259b087ba55a3c0a6"
    ],
    "Source/Seekerland/BernPreview.h": [
        "1fb6719db8015e8d503d1d6459e61898f1c2808af9c63d08782ef61d34642b60",
        "d67dd2db3e498d00ea4263e50224a8e7ad2e7749c194a0b5d592104472add6dc",
        "9cae1fe43904f7db9cbcd607cf4dccd0a27b37d7fb5662562fb62115caa70213",
        "40f131781ac6e96151c59b13096d2f83ac07f22e269e7a86e7ba489528901541",
        "7b613dff43530ce815d6731db87c229e7d41e1461947328e0749945ba8c866dc",
        "d6367852ae2106e62d4b9dfcd370bd856d435c62703b3020f67e8291394ea201",
        "670a3723d9b26b1ca5f81ebb0d7630569cde7ee3567a64c8a0f5493e7ffd73a0",
        "8fdcec895ce4bc9a974c07d3bd44cfdeb9e0d2dce3cc09019de071efefd88556",
        "7349bf914553c42e6b7fa2239f30a9ddec52eec8739cb733e843bbcaef96152d",
        "c06766983f5ba17d6fc940116793ed4886df3d3233bb905c13c9948c3d839801",
        "c576d87101b26f28961f035449d83ab03db74c0eedee07ae495a7ad815a5ecb8",
        "38a9c283c3e18ce364d4719640a6fd8c17f74fbc44338ecf73cf80204bdd5ad1",
        "c9f48f85cce7a4d7cbd428aa5d7b7865ffff4f257948c6aa9b32161a7315cb88",
        "339963de37c14de0ffb40a5834b2a74989116e33529d349ac63157607b78e5d2",
        "c32bf5040d5b8342b077b3e29733b4569d23e947fb8bf0c9d0daeb3766c3fe4c",
        "892222ed7b68b886ee9483ae28cd4cda86c9ff8555178306808039492322e63d",
        "deb1977d039f80f880918f4f126a5aa8259472f3a3b23f3b4d75f34ec586205a",
        "f33fd0eecf6007745d8f7e43c9fecf1162e74880b23b0b23b35910ee3279d79c",
        "387911564857733fa081282650c5b923087e56e509af11fac1e77a8c60509d4d",
        "4cb1fa4a63966ae9cb0cd4dfb71a29c01eed29344743d81142acc74053334a7b",
        "47e41c095739221faefec40e469acf0a5230b8e1507d0daffe4b1ce63d1eb8ce",
        "a7616255dfb84dca63bb476b2c7cdcfd0aa5b635cb5e9434e9a45a03f44e5727",
        "5792cac3ec437bfba6fdeea593fa7cdb85867c4d4639a8ab0e2fb2a2275dd81a",
        "3674cb02ec5b20fc333f07b13c4542d0ba7538e394f9d67c978919194a0916e2",
        "fb9573ebcf9603be720c84fc7e45e4ea47bac34e88b38b6c608d16888615af6f",
        "d9e9820003c3676fe7f62a7a03b41c00a33438f60c04629f7563b9514d407b7e",
        "f60c537d41e687f29c62895204ffcc0cf75e2e081418354dc662fb5c4d977422",
        "b5b2cf412dd5e846eb1753f84e60f9bfe4a76f57ff28c6a3ca79e8449664fe8e"
    ],
    "Source/Seekerland/SLRide.inl": [
        "2b3a83f64b4ebf92d91d5639d140a9465883ab05e955d32a79a192abbcc2f54c",
        "d8b2430bedd26c0834400625fcee0a73b28d967d3f62915bd8b2a010d2147b50",
        "16870dee8ac769d2afb5d4457de64b9b1b813727314af0b04836f0fb09b4160d",
        "e8163ba977c87db99e98dca8a527575315fb9c5a61d5eb3b885806d22e0f5279",
        "6210fd732cd8d1fa62e0103d8ad72761999af849bfd969ed8fc44953f45868d6",
        "fed8f6b48e9fe9be850249d7a0b24c3a3c4137b609cfbd6ed06fad5cecebbc44",
        "095e1ecd8b32f16fcbeea625559f242d15d9c9358f1960ff70ff1c1a6367d3e5",
        "f1f6268cff98ef2aaa4a011f618af063ce1ad99c22ac66c7434abc6c735c84ad",
        "c41ddaec7e3ecc4427aa5bb79030e0c784b5c1676dc8a55298b1db6fb31f45a6",
        "ad37a72963bb8339734f5bb661034a2b6f5b9c3329bffbca4c35f3cfeb0465e9",
        "fb741f3fcb8f50b428ec8eaa56337932c38d18fe289413cae9c8d1906c2741a4",
        "b3bfc1a1dd8057ce911a6ae7e2bc6df9796480988fb725d87ae9db8892e37fb3",
        "ad1941e8ec9ab3c8a479d203c7935cba933df2386c2827339757607a47a1fd5d",
        "2ea89d3d525ab467f0e9f200ae07a421a0a63c75b796292815092a857b427fdb",
        "2c33d8e08001093c5040c45378728a79cf830da97bd71bd053d0df38a0edd666",
        "ae78574af354eb058e8abf6c27ea8522631be6201a0a0529e61b3b8f6a3379c9",
        "3329bd56f57b5fffa2ed6586130174a38083300bc1f854c539f27c518b9a6c4f"
    ],
    "Source/Seekerland/SLReitProps.inl": [
        "32768d8d7d12916416e590e27125c505f8b266aa7b3506efccb19b32b37807e0",
        "1d0fd4ade1f551b685ad30d291662721199a48912119c78b37d01b7a25c3fc2b"
    ],
    "Source/Seekerland/SLQuartiere.inl": [
        "f7dc844c592393c7565b9ae03daa5ec22a041d4defba180e42462ae4ffdfecf4",
        "6139cb80f462fe4edc5902cf83f6fcc31cb9d5bb6a448c3db0c4258ff4dd7e9f",
        "f1358084252a18f7b504eb7da42e8e8b1b6b133f57424af8f70977d7961d1d37",
        "d76c637209d7c44dc782253f02b356b5b823c1db99aedcd924261b2da81afc41",
        "b8c7464f0badb3b8c54224b60558c0bbc99e45dc4d69efb7f72c7f944057f4b9",
        "6da31b8fd9a439020be57486a13324689e1145ffe8ffdf3577334ee881137292",
        "04f8cbba15aceb985a26c90e4e03c74089f5f89ea7b2024081e4159814744e6d",
        "38d25d4cd059ff67cb5c54ebb1421bda39462683aa5082cbe177373dd88b69f4"
    ],
    "Content/Python/sl_import_city_props.py": [
        "f5610e1e04d8db9792d9b27c9bf13aef13054340803cc2cd399e808797a1dabf",
        "aeba66bf9c154ef66e18ef72ebf8796420639a5b0eb8663d1b222912a2aa4316",
        "ac1c7be0a64787dc60235738389c84cd33b4e9b253fcc25eb41d42d533130d40"
    ],
    "Source/Seekerland/SLWeather.h": [
        "d20c8656277bf147716e3d6132820262a40f63613199fefefdabbd87e111d6b8",
        "eaacf2b02997c3a3cf6a8089c758cccb0c021c4375e9ad39a891a0c710d28056",
        "04fd86fd2777584adb9a0a7929e4a315922c5d6e026c34bda1478d27aace3860",
        "32dbc729c29498c5d401648f0e711efcf88d1768ce8270aaf1160dc9f8e9965b",
        "361a90d3439c6f969faab649e27f12492c680ee8bf61ad37b0b77284c6f8e520",
        "9c0f0e1cfb0539c1266e0664755e61fc17aaa77376bdfbf3918ace736a494bbb"
    ],
    "Source/Seekerland/SLProgr.inl": [
        "c09cfda9b3d764802ba9e3cd9ab0293fa00e5da57c8eeacab701491cd98d54bf"
    ],
    "Source/Seekerland/SLKocherWeiher.inl": [
        "9bc973dacc62e7894b22ef7a054737afebd1b1b38a0ee4982b0b3d15d5d2cdc5",
        "eac63fc9b08e383fcef292ccb8df04d20d9904d48ce1be8062d476f165531678",
        "5e99817acc2799329388b95bd436f420570b8a196e369949e06b6426aa59174b",
        "86b63837b5eef515191bfd52264381808c1870b515879ec515f95a549c531182"
    ],
    "Source/Seekerland/SLSitemWest.inl": [
        "489b57d80b806d3db29877e372c8df914fc18a365c532b4db635fb2e2eeab29d"
    ],
    "Source/Seekerland/SLWabernBLS.inl": [
        "7199aa9bbbd35b22e9dd3b0f6c80ee76609bbf7b63c3b2380e4a8a0f910dcda9"
    ],
    "Source/Seekerland/SLKraftwerkMatte.inl": [
        "53f3639bf24f3fd76cdf86d6cd01a750a621bad5b38e83ad1611e845a2749eaf"
    ],
    "Source/Seekerland/SLMonbijouDetail.inl": [
        "71818189baa209f8fa3b75619c7c04e61614f30a4ea5c42d81e82fb2041709ed"
    ],
    "Source/Seekerland/SLKornhausFoyer.inl": [
        "2535adb5d832e4697d027412278d0c62a6ae8828e3a7d733ad6e459aac01a6c0",
        "52d3fd65be041b5da89bccc2a4e2983b31f043e0b8b4d8478fab629754a7d7a6"
    ],
    "Source/Seekerland/SLTramRide.inl": [
        "64d3f7caf489319bdd621dca642e77bb7f469818fca3f837c4099735b65b18f4",
        "830f1daf56e57a3034c1a8f1d07992312efbfa95761afe40a16e6787078555d9",
        "8efb57232fc2333f3693ff7421f6ffa8f8eeadd20e5ed2d66d65be663da078ec",
        "4fb04d41175adbb8f3f5a098c68e8912265ff67ec6debc787094f96fd89941f6",
        "dd2b059288b0e593e5e64c3eb83452a6fbf476a1c2fc5ca8b3fbd30374f3b8d3",
        "faef855547fd39bcd0cfa4225a63be68b1183ba7bba6c9505cc982377c911291",
        "6f4af2dd994143b56eb196c734571c00c9d553b9cc865b29ab158f9002674f6e",
        "027dc2110bb853e7a53f7e3bff2935d783be42888fd0644cb2e7e4226458e0c5",
        "3da6971ae84ccd287e5fd131ba1391fdd3b1832a4281c908285f3c3919cccc3d",
        "49d206e4466cf1d3506c803a13604109bd1d6d432ad5d52e0495600981848eb6",
        "b5731c98e121c489f7cfbbd7ddec81cdcd65911f489baaffeb1dee5d5f2cd204",
        "ca1154fdc0c039fed95287ba6ea7485065f3d97ff1c65c1bbdeb533d1179ba27",
        "3d575f2f0ad08c56b73efaacc701ec0efb951d894703985f6f4f572783b774f9"
    ],
    "Source/Seekerland/SLTramService.inl": [
        "9fcaae413378b8f1dab330692c3b615761291d8687b95dceb8fed00723da934e",
        "97ece8608ca6df02ea7df79934a6ac00a96122dd4cf0458c399b834e8bef8498",
        "fc43addf02011f1c08f34571d89146bc8ddb4d647d12ebf665dc7a57a6807e6d",
        "97e21ee905ed7f358bffcda31cacc1b7e00703023b89fac0f39c48407a1ae256",
        "b7d46f81fdab83a13fa9dd4ea16cbaaf9e27e6c60a664e2657699b2453d90e91",
        "6cca98890b900e3f261332b662c4642fb83f37b7148c9d55abc46dca138157ca",
        "acdc7b1f71cad0a5b443ea550a0d0f16a6a2efe00845b59e15a4591b60f81607",
        "d03d17c97ee1622ab07a9f9a1d8b997246f05cc3e75109d30b716e4de72509c0",
        "061335d6735a2ae181c2e944997168530651d68a4b26ce1f6dff52cb730bebb5"
    ],
    "Tests/driving_test.py": [
        "f67319686dfd1a8f354a4dcd03b700cd488addf1a62721b23ca589db7850bb2d",
        "2ced7bc0378444a2539978275966ec3b061ec34a74e3662617b581ed9295444d",
        "eb7d392fa59b4a23dd51b10e178f5c69d0f0eedbf15fb2903966f00075a0d6a7",
        "bf6a9b318459ecdd853331704dff15765213b87cf4557376267907ead015b5a6",
        "68ae47674f9cad5f00103c5ad3e9e9a5600f01ea2449007e160dc9001a12d7e5",
        "cbd9df580dc1ebc71b84793df0c12fb505ade0c48aadb193f7947e3e3e119a13"
    ],
    "Source/Seekerland/SLRunner.h": [
        "4276f47c99dfa600cf219ef0362d2b90560237b40b440c37cfc8bdaade5c8743",
        "b3de7e64b589d7e0a4240dc419ca323141421a27a1a99dbf7cc2dbc220cfd8cc",
        "e02eb376c9641761dc486795f5f25825cfea4d208777fca75edd7d5fb771e0b6",
        "573deb91099fbfa439c68e46f8ba236e2e765274396d53ad1ca7554ffeefc043",
        "74db57d0bb29035edae875b14df2cf2e18cde9025dd7207891938f4c63825103",
        "af553aaef9c120cdcb49221b13de3dadf2faa9b565dd4f10897fdf7899ec7f16",
        "20bb898e52c49306cb1a28e8f6df06a0ff0e1216756afdb7e02f341848709031",
        "36761e3e34d68d9d15d69df710678d001c731c3910a9fd8ff0dba05ee5684ae0",
        "4f663e2eccc15b1350415397ccf9190f44818cc97775e53674dae72c8f448ec9",
        "263442aa734a8889a9394a09af9a6614c986fb5b6579191ebb998ace4d43d91c",
        "6b9442b721a5f4755ec4d43c31262e86bcaeffb36789fa6d833790b360e5713f",
        "37d1089c1597edc334755288ee3ab00e13027085ff1bf0f9c7728d684845bf78"
    ],
    "Source/Seekerland/SLRunner.cpp": [
        "b9de3cf4ffe4adefcf566c23b6676fba96f3b63ba623b4b3a64e62e75b687e7a",
        "ca1bf2f5b3cc6279204b4d4de0c10262e942d248fb1d492175042cc48efc1cb8",
        "106eccf9858b1c82b57b1918e7861922fbb64656fc1310aa741536df43a93c9a",
        "be5c5d5c8dbb5378b279f8089634b3f25eefaa3cf2a67888367217b8a2fd362b",
        "cb62a0981d1ea6f08ba3d426265bd60aeb47eab78ac82c871e4318395268c781",
        "e990f7f66258682c051da312c099ce16d0199d95694a644cb2081f3cc7bc8a7b",
        "9f6c54a097281634ca407621f73c016558e5ca99c77e8c0e5821eab17a6ee9d4",
        "c6b986f64672e2a29b81561314ca2c85bf22d608165d342707dad8d7a1b15853",
        "eb714524ab104ee02c57ebf3a0c20505b5ffa0d3d4d0d9ba100ccff5d0d27622",
        "c998706f44a0b9408aee2e32a6894177bc3a5d20d895ef5958c2135723a1714e",
        "8970dfce35310540230ed37406d19ab694ec6890b8b61740615ede942fef9603",
        "a19cd9e4df346d5a7abd6c476e83035c79b1213d8b07e2ed687979ed57be3764",
        "86c7f8f33695796720bfa1962dedb1951148f403a8553cd4a48eea4d5b840275",
        "1a59d6f6763ef4fc81233ea2b10070b08cc54edc591528d96fb9e30ce4bfb937",
        "e26b791063203b061359bb206f831291468835a2655c7eaa49cdaf22d905fad3"
    ],
    "Tests/town_life_test.py": [
        "108d5c3ebd61f22fe4a7e69f989e72947d3855e4b12c418d70d1c25f79b5b1b6",
        "392cb144407c90fffafe32e4346bf4250e13960013d9d9aa3e2792925aff047d",
        "f736b1360a15f4f552e71cc68cff221bd9a1209cb34d39bb39246cbed710c8c7",
        "2ca923e99a25850a48ab1a23716b2cbb5502c0759879d1464bb8abbb6c2bc2bc",
        "9b6c828677e17151c9e6023dacd9d7c37a766c46a4a1bed638a5da6a2186b640",
        "02575297ad3a53db915909c6e5e062d5da6a6d5dabe2ca457f9dc01292cdfd48",
        "2fc09d364420ab8d361b28e7ca5a5bd629a7ba79fb30581c669ac056730a2106",
        "7610fb2621cdab03655e968098bbd05da66d4fd676120a3bcae649d99ab28d58",
        "b4176adb7297bf361d4650da8a17c1616628c355eb5c1535433043821a9fdc80",
        "8664390593c8d9441206882e5329127c6009429299fd4e9ec5570ffdfa0714bc",
        "e2e12b7e331d5f160103d6e4ca6065e1d6478542ff55ad43fd139066940e843b",
        "5ff8c6431c5f9ec09a052ffd3135a328c5e9155710956f3e1faa6729015a7d37"
    ],
    "Source/Seekerland/SLStreetEncounter.inl": [
        "73e75f81c78baa96e8eae578de6fbd0d660c4a9046dab0ee6e820f21185ce4d5",
        "c573e10aec96f8745b4091e40410cdb003a2e90a20600ba43d94593aa67e8594",
        "9d6efccf4074eb98bb94e6b4c09042482c0aa9b1af35c299600a478851f296bc",
        "c0cae5fca4c0abecf16edfb884a3821d8ff97b4dc141ab837d6be55039f9bd0b",
        "d4cd835dbf386b432610e69e3402faaf13b843bcca9b760ba162c54d4a819aea",
        "0d0c26ecf8d3bc8650b3cede87d9218086a6c2bc789400a19ec2121140376b30",
        "09e327b5322c5cba674272943978c62e6a7290afad00f9652b67a8fbfa1d231b",
        "eb12232a5c9304d7f293c49ae0f27049ee32b98005d46c0cc9ec35769249302d",
        "d2e4a9839db7ed0d5e12645591f9745ffd8468b6c01bff7d06d3a4c3f78bec02",
        "6844b6f1bd5dfd96f570fa85e4221de03bd8f9f6a162a1ee3fde84e6cc29c5f1",
        "76027520db12baa67bcb91216533c56a392969fa0d4236944cc57f843b0708ba"
    ],
    "Source/Seekerland/SLRecovery.inl": [
        "ff20c31ccaa2aa476fbb511cfc2cc6b26099facec6685483f434e8f2939e65cb",
        "f6cce3f368d21cc573cca02a0a7547fdda6da4174ba28e47c5b211c6ee140c27",
        "81a6fc15bb585976022469d5069ceefe8d9e0189f395dd8a188ca19a6bdee7ec"
    ],
    "Source/Seekerland/SLHirschStop.inl": [
        "4ac412ee38be9e733cb564055473f9c8e527cbd45dcc653ce192163cef6a750f"
    ],
    "Tests/bus_test.py": [
        "61fda010eb88657bc0d312b3ee3d5c1325d6aab0a3346aaa9dbc55159e65f1a3",
        "a0bd66237c2498842bdc2a78c36bba60def4d5b714d24e4920523e9ca77f1228",
        "ebedd5c6b9c9a29e456fa0e41a438c414d1afebf519e086aed850747292894ad",
        "fec4f9a8fb3507a8c3d0c7c42018eb4f8c69bc178759ec9050f104cd0373ed03",
        "65e92b21d688164e207c9d497c6e8d276e5c96334280d590d45530c4ebf710f7",
        "e7495a4caf5aa382a7fdaa7797e01bfc55fca34f19286dadd4a02c61c51a5744",
        "cdaaf6df1f49cde5c9496003cfe208a917ebfdd30995ed92605ccaa8387af617",
        "11f519bb68e6a8560f91c585b8304a0faa4bafdd4e4f806e48f4c864a042aef3"
    ],
    "Source/Seekerland/SLWalkGuide.inl": [
        "1c78235978a79e1f3b60dd6f11189744d5df95cd064b41557a9d03c66909d20e",
        "4321d8616967599407a68df781fe0bd39e1cf28b9964310d0af9669919cb0be6",
        "b01280696dffa8d1a20444fb582e95f140ba8137dfcc13f08b3e8d62dd5024b2",
        "0167d0b8806b0930e1c5b6d7684003c72d5337137f088e2d76c491c78acf0e19",
        "886b8855738d722967ef1ec11685159ef7bb054463adf47220f48cccc8c00d3e",
        "25d6ebe3018b45fbb82c3e5de5d2cea2216cd413fbca9d86bd1b04525b93629a",
        "4970bedb4474145e339bad37db058211318112bdc6e9b33ccfdeed6c1b34c33c",
        "9810752978f25041059d4d8d9f8f4121bd4d71ae48bc948487fd1fbff0c73d2e"
    ],
    "Source/Seekerland/SLWildhain.inl": [
        "df5555287568291e4ab5d2cae60e9753315c17d150143cf921fedd0e8e457737"
    ],
    "Tests/sulgenau_test.py": [
        "924387a8c2cac41a36b6014252ab4c24760a9f3d69e234b8fa72fb942ca7a937",
        "31d8fe08e9c26dbb0b326d562711853484420b1a7301288ef38b37d78bf663ef"
    ],
    "Tests/walks_test.py": [
        "055d0248be2ad798f1e2256d9f02790f23abab4eccd8b82a5ed115fc21594ca4",
        "c198e0cf3997a500566fd63b9e7147d78b7707dc63a5877e74cfad31667f247a",
        "e6e6fe88de5375b3912f02d70342a86107d486de624c9ada3c8978f3d3444f81",
        "9270088cf35652f8d7530e294fde9bf498a1675388fe85f0ba0ed98081f8977a",
        "6a72b9c0fd5b27294fcf8a88dbff61db0d77ba346684bfa2c0556e527e959e78",
        "2683823dd022234513236d967f99452306d0da8d85764f8cc60ee9c15d2d4c0e",
        "8304f21aa388deca914169b066aa54e5a5e54dff9402c9c2a941f569fe5fb344",
        "82ae17fc804a6912c57fff3cf84d11acc0c2b50f85be0e25f5825117224aacce"
    ],
    "Tests/phototour_test.py": [
        "f09a1318212d7990b7d65035540801cc1e62be9bf4663b36499006a27d1a6f60",
        "ebfb5316d6d7cfbd6b1c22b9265b8be45051db8ef26d918827da74879a11b168",
        "93a0d6930deb0369b054fa8f7da725e816be46e8d5956ec4088aec85b2edf825"
    ],
    "Tests/region_stream_test.py": [
        "9afe7495794c1acb1ab12b937badfbc411abb2721eeff3c7c4f5d8964f23cac2",
        "69af13b09f0170a8d15b330088798581b06168901dc135fe8c553a818c04c488",
        "cdb43376ffe7c77948d41a7bfdc3812eeef6e502c50399dfae46e02d4270f548"
    ],
    "Source/Seekerland/SLWerdt.inl": [
        "b4dd5c5605418a4ea03932d497a3e00dfb17d37702dc65bcaa1856737f8ff03e",
        "ddb9649b64f985c3deca6f58b96175788dc5a9bd61c49714d942bb458f8a6489",
        "49b98afd64aebc2f79ef9962faf07d77b15cf509019f9aec5cf3ff91caabc8e2"
    ],
    "Tests/runtime_test.py": [
        "37bef26fe3aac16fa47f65c3edb8fa92376c4407739eb8070b891fc26099f07d",
        "6ab4e1a76952f8e88f0e2a8e1c42b5ad2467234d721cab3ed8aab82cd2d862bd",
        "61ba768a010e3459254a82f815668aac1600a9ffd30ec0533bc0b11515c144cc",
        "81c866d97ab1d060b97e9b102bf7431b36816769becdfb58e6d4b06166e564dc"
    ],
    "Tests/station_walk_test.py": [
        "4a628ec8dfa6653984a95c90b4191e934cb7b6b364ab78bb08d2578ae1fccac5"
    ],
    "Tests/track_test.py": [
        "ae97aa36e442152c0481cb3460665d4bc7b0dfdd7076ce548afd4fa911f013d5",
        "f9e4d5be86689d7b0f06c1e0fc74b930050514c843679898ad0d291ab8862c32"
    ],
    "Source/Seekerland/SLBahnhofWeg.inl": [
        "144b633a817cc0fc436ca8c8ffb2c3bbf6c36135edc36bb2f3684e204a5bfdce",
        "62b79eea5866b8538394169a3ba970365581e3fe36fcb829caefd2ef8d7b8660",
        "140dffd2076a7d7fa2f584d4568a6c58e4cb042110eadfd22fd58333a288fd9e",
        "e33d3787887eb4f20031f58db878f31f4d59ee73286015f0a691d2825728524f"
    ],
    "Tests/station_shell_test.py": [
        "5456976b8d5e6367d0afabf2ceea107c549a74f6dcd0232975cdafc509e75307"
    ],
    "Tests/welle_access_test.py": [
        "6492bf7a16222e2a22ae09cd52bcac0a2da3763a27d4962dbd704f74f9c5c733"
    ],
    "Tests/oev_camera_test.py": [
        "e229e3b12a0e32328fa26343984044dccaf31c20decb136d11e74d4d7e10de4b",
        "95dc8e26cc2d4577c730e9b2afe7cba2b486425e57243f3c32d8ebec548f8043",
        "52d2c71878424f4948bec0e35bbab60390f9987c226b6f8543ecae754f227915"
    ],
    "Source/Seekerland/SLCabinTrial.inl": [
        "f67377cd54491c6caee2f5a8241b1045589511fcae9272a48f9392b5368faf03",
        "7f86edc0a0f0f1272c588f1037fbf86eca8cdf9a81a4e6896a809e3dc1cb953e"
    ],
    "Source/Seekerland/SLStreetTrial.inl": [
        "4e1d6689b4f29ff2b82e4c8203c620cab3fe445c5b785eb171e96d4d2c82323a",
        "c73bb607793e65c6bf1de4f64fd38894ac0ccfa0d5b563f718fd084ce333a78a",
        "2a6978d281a746df57edc2a169ff52554cccce32e02316dd0b810437b3ea184d",
        "2a149fcb0926e538a9264e3a43513eee1418d0e60c3d6093d5a8d436e3c78418",
        "59b477ff8cde82b3e75807225e787232ac60679783b4fa8f69baaa69bec70668"
    ],
    "Tests/fleet_test.py": [
        "06d1a5078961071ad9e7271fb7dc1e3cf114171ef7a039b33bd7cf4ffcb9ec93"
    ],
    "Source/Seekerland/SLStreetRoutes.inl": [
        "370ca14c6a5e17cba63be161aa306040a34877eb0e64c1e3567caca2cbeed9d9",
        "ceae1a7936d04531a8d19d5691995edcd4639fda176b649aee278f858158d77a",
        "6ae72d5309112cda47509eaa5e127eb0bbb0b1a6e70798fdc62c6a7384eac114"
    ],
    "Tests/street_routes_test.py": [
        "0e46fe59da9b39d4ee0155c4a174578c58622c91c872403529ec041fbd56b3f3"
    ],
    "Tests/encounter_ai_test.py": [
        "3ab1c760126c20d9ef2fb2c9f5ee91f7429b8ea0482abc4554e1f8a3dbba5eed",
        "8a772f41ded58ab25f5ea396886e7ecf093eb72262f083f4e2bd592ed3ac85ee",
        "0fe27c325d2fc790163b12345b5264443d4cc04ddff7b819d8e8943945cfaa9f",
        "0d144b27cbbf409cccaad3d8995e13cf985fbdc9d61a213343f4669eb8208674"
    ],
    "Tests/region_perf_test.py": [
        "d53f018a2532ea64bf59c1ff50fe4a7e7a995765193e6d7d9c733099277076e6",
        "25c72e19c9fac8e99abc66478253d1a0dbf07c5980b0435bfc2f92dd7e86b607"
    ],
    "Tests/melee_camera_test.py": [
        "e5ed7af16b27769209bdcca769941d7927fd115f548b0dea5d60a17414e54831",
        "854d40b675865113d968c5437e426fdfbd39d681fa8f147a44f4ce2e76ecb46a"
    ],
    "Source/Seekerland/SLDriveDynamics.inl": [
        "c03135ee54b9155b11cf9c88cded0558f241c0032d3f8d992ac8ef90802d1650",
        "43191886c07a9889dbcb4400e9fafaab41ea39e7bdd8c88d86d7aed268c87120",
        "0b45b93705969b559537cf2cbe0b640c45a1710d47043026345075de8503e69c"
    ],
    "Source/Seekerland/SLDriveTrial.inl": [
        "e5890d7c18ba9a01ed828465d1bbef915889c6a15e67956d9dba7fc215e5da0c",
        "b15d513e2c56abca821f7311170a244d6e68141688ab6947c3c8d64d65733792"
    ],
    "Source/Seekerland/SLTramCab.inl": [
        "6c992728da57c31734143b0bf1dbd6ffe48b5b1577a99fd3060edfc947635564"
    ],
    "Tests/drive_dynamics_test.py": [
        "a85ea7b7e78d0f96ed3d58d6f5499e7dc324c99c1186a6bb1ac465a3a99e29d4"
    ],
    "Tests/station_platform_test.py": [
        "c7c301e861a6e8e9966c30826801b5907d0b4315e69b6145aa3b9072702164f5"
    ],
    "Tests/traffic_grid_test.py": [
        "b9ca71c4b5bbfab953a60270648de62d1c33532fc7a74e3c30a71f6109f6de41"
    ],
    "Source/Seekerland/SLRoadTrial.inl": [
        "a6510483069d40556835497e78993490cb5fe092b52d7d37eb217de1fdb60a1b",
        "2ac2d8406d859a16fb330ea1a860abaf8b097de9c1d3785771f5393c78878915",
        "612e68385332f7d7a15263d41d155b1cfdfbb1971c4649832dfb0304d11fbc43"
    ],
    "Source/Seekerland/SLRoadTrim.inl": [
        "e5b18a686b83eb93b211706f8bd47906821d45fb94137e2d9d53539bb74ac802",
        "36d26217e489b522451458cbde11974df00efcdf6259dd7c23c2c95ae33e7c45",
        "6658a9de5dee7dd416d9a87798bcbe99a024d8c1aef5432b75b92fe7f273b306"
    ],
    "Tests/street_atmosphere_test.py": [
        "62c34325f90aaa92c94e49814dd1171730ef1d2c503a091d8507f2051d69e673",
        "9b9a4074c19bb3fb14cc62666c9608637fcda5f8961b0b9b0d692137b5d771f1",
        "a417f56b6f0e274a66fbb4929aeedaee32d54ecc324d167bb14dabbf5db8ac12"
    ],
    "Source/Seekerland/SLBahnhofhalle.inl": [
        "a22f1af31181f6a67a81a9f9f192cf5ebf16ee4e448bf552df997b4d661b2c5a",
        "21e28f06d64ff562dffb92317e961b7b77f772bcd13bd42aa73462fcff83948f",
        "9820fc6983fc795cfd19ada6ede8f460c740310847757d1e4a9b50df39ab8b6f"
    ],
    "Source/Seekerland/SLStepMotion.inl": [
        "bd54bbb8228969cf4f8f0d86c35165a704bdb1edcec4d14122ea9bff9275c3a3",
        "f90ef611d7f1b84107c905b4d97ed708ccf7336726a6a169f6d7462cf994a763"
    ],
    "Source/Seekerland/Seekerland.cpp": [
        "6f8fde48c99e26839057471c140dcc375a3ffb84b15d95a50be9d677928af35b"
    ],
    "Tests/bern_frame_test.py": [
        "3572c70cabbb9798787a47ff3ff3de39824831b759042a6daf043bfbccc7b11f"
    ],
    "Source/Seekerland/SLBrickwork.inl": [
        "f91370421a24d08dfde63b03a2169677a5881dde77a08da3fd56e2963eef090c",
        "1cb970f67734fd1ce3b4bbe5ed4b6392aa7bda6ea787e5adaa3033d71f0d5e75"
    ],
    "Source/Seekerland/SLFab.h": [
        "b4df23e80c75d79b6f1064b6d71e3ad8a3e0b37f995a515c8bc27fbbe8abe811",
        "7aefe3d523cce18d78b802636b8f58810972f97772273095cb7954678338363a",
        "d7a6f513b4857c6864292e7724773a5b0980de761c1b4313cf71dbe4622341b5"
    ],
    "Source/Seekerland/SLKocherLaube.inl": [
        "a69c0ae2ec8e68d298800d4dac4d89db046f5f852c41d7a5d7318bba55fb6617"
    ],
    "Source/Seekerland/SLMarktgasse.inl": [
        "7b60d6b9b45cd58c1f3cee6e0ea3fd8489bd8c7b7add1f3c360cbfa40d696569"
    ],
    "Source/Seekerland/SLWeihergasse.inl": [
        "f504b03f1be2f103c754c580007449ef6aef8c0127776befc87ae1bfde655a20"
    ],
    "Tests/hud_test.py": [
        "c3a9d705485966ce291d8d7d3ef1f4cc2cc243f5f8273e24ef63c1c80a534e9a"
    ],
    "Source/Seekerland/SLCampingEichholz.inl": [
        "db460afbff679228033d2d487fb7e0b5bcfbeeb87802636488a2e5f9c33f8d18"
    ],
    "Source/Seekerland/SLChaosCar.cpp": [
        "b5c986723ad9e250ce7820a04de012344d784b34f47bb2220e07968484b9fa14"
    ],
    "Source/Seekerland/SLChaosCar.h": [
        "cb6497cce563f5655944d020f00a4c56bfa28ba7a7294316beff7b1479c59632"
    ],
    "Source/Seekerland/SLChaosTrial.inl": [
        "da28dea689c50e29de58c9284350b0ae754c7898622d66fc35c0995118f8d14b"
    ],
    "Source/Seekerland/SLFalkenplatz.inl": [
        "acc18d15f9e528cd6b09cee57e6cd2d13e16638a8a4c5700634c4c35ad3e9373"
    ],
    "Source/Seekerland/SLLanggasse.inl": [
        "ac4713e635c90b92be0e5065078a1fb244b605d9234ec98bddcae2cd50342054"
    ],
    "Tests/chaos_handling_test.py": [
        "dab6b942e5b3903d14dd0814b169ba051ff490e4fd5ad8fcaec5cbdffc534810",
        "4f7e4eb659382601b65d9c2c928a6bf2d34893c53cace219f50801982c259ec6"
    ],
    "Source/Seekerland/SLChaosRide.inl": [
        "9ab3a3e997d87e906a5736db9be01b05e0fbc256e19bdb38bc0ce27eb9704863"
    ],
    "Source/Seekerland/SLAltstadtFenster.inl": [
        "a1642958f504e82f40f045208508b01eb7a23d90986d90ddbdbfca59930dfe91"
    ],
    "Source/Seekerland/SLBrueckenband.inl": [
        "575525bfe350e68b8fd88f5736e010b8761a074a27c53bb6b4dff2411650c93c"
    ],
    "Source/Seekerland/SLFlora.inl": [
        "bb469572192116437ee8ff9b7804b6744e0ec6474ff6934d14b77945da6c8442"
    ],
    "Source/Seekerland/SLPerrondetail.inl": [
        "4d1de2216f1009e92e435d6b065de660c417a013702f8ca18c6377b855e07718"
    ],
    "Source/Seekerland/SLWallAge.inl": [
        "373e6857f1f8049987c2af22f004dfc4f326334faa6b41f05adf308347d13567"
    ]
}


def digest(path):
    if path.is_symlink():
        raise SystemExit(f"Verknüpfung übersprungen, Update gestoppt: {path}")
    return hashlib.sha256(path.read_bytes()).hexdigest() if path.exists() else None


def split_engine_settings(data):
    """Retain the single device-local section Unreal appends on editor start."""
    marker = b"\n[/Script/AndroidFileServerEditor.AndroidFileServerRuntimeSettings]"
    project, split, local = data.partition(marker)
    if split and not any(line.lstrip().startswith(b"[") for line in local.splitlines()):
        return project, split + local
    return data, b""


def managed_digest(name, path):
    full = digest(path)
    if name == "Config/DefaultEngine.ini" and full:
        project, _ = split_engine_settings(path.read_bytes())
        return hashlib.sha256(project).hexdigest()
    return full


def plan(source, root):
    changes = {}
    for name, (old, new) in FILES.items():
        src, dst = source/name, root/name
        if src.resolve() != src or dst.resolve() != dst:
            raise SystemExit(f"Unerwartete Pfadumleitung: {name}")
        if managed_digest(name, src) != new:
            # An installed project can check itself after the editor has expanded
            # the device mappings. Never export these mappings to another project.
            if name == "Config/DefaultInput.ini" and src == dst and src.is_file():
                keys = ("DefaultPlayerInputClass=", "DefaultInputComponentClass=")
                rows = src.read_text(encoding="utf-8-sig").splitlines()
                if sorted(row for row in rows if row.startswith(keys)) == [
                        "DefaultInputComponentClass=/Script/EnhancedInput.EnhancedInputComponent",
                        "DefaultPlayerInputClass=/Script/EnhancedInput.EnhancedPlayerInput"]:
                    continue
            raise SystemExit(f"Falsche Update-Version: {name}")
        current = managed_digest(name, dst)
        if current == new:
            continue
        if name == "Config/DefaultInput.ini" and current and current != old:
            # The editor also writes expanded mappings and device settings.
            # Preserve them when it has already selected both Enhanced Input classes.
            lines = dst.read_text(encoding="utf-8-sig").splitlines()
            keys = ("DefaultPlayerInputClass=", "DefaultInputComponentClass=")
            if sorted(row for row in lines if row.startswith(keys)) == sorted(
                    row for row in src.read_text().splitlines() if row.startswith(keys)):
                continue
        if current != old and current not in INTERMEDIATE.get(name,()):
            raise SystemExit(f"Lokale Änderung, nichts überschrieben: {name}")
        changes[name] = digest(dst)
    return changes


def install(source, root, changes):
    saved = root/"Saved"
    if saved.resolve() != saved or not saved.is_dir():
        raise SystemExit("Projektordner Saved überprüfen.")
    backup = Path(mkdtemp(prefix="Bern-Backup-", dir=str(saved)))
    print("Sicherung", backup, flush=True)
    installed = []
    prepared = {}
    with TemporaryDirectory(dir=str(saved)) as work:
        for name in changes:
            dst, tmp = root/name, Path(work)/name
            tmp.parent.mkdir(parents=True, exist_ok=True)
            if name == "Config/DefaultEngine.ini":
                project, _ = split_engine_settings((source/name).read_bytes())
                _, local = split_engine_settings(dst.read_bytes()) if changes[name] else (b"", b"")
                tmp.write_bytes(project + local)
            else:
                shutil.copy2(source/name, tmp)
            prepared[name] = digest(tmp)
            if managed_digest(name, tmp) != FILES[name][1]:
                raise SystemExit(f"Fehler beim Kopieren: {name}")
            if changes[name] is not None:
                (backup/name).parent.mkdir(parents=True, exist_ok=True)
                shutil.copy2(dst, backup/name)
                if digest(backup/name) != changes[name]:
                    raise SystemExit(f"Sicherung prüfen: {name}")
        try:
            for name in changes:
                if digest(root/name) != changes[name]:
                    raise SystemExit(f"Datei inzwischen geändert: {name}")
                (Path(work)/name).replace(root/name)
                installed.append(name)
            if plan(source, root):
                raise SystemExit("Versionsprüfung fehlgeschlagen.")
            verify_exploration(root)
        except BaseException:
            for name in reversed(installed):
                dst = root/name
                if digest(dst) == prepared[name]:
                    if changes[name] is None:
                        dst.unlink()
                    else:
                        shutil.copy2(backup/name, dst)
            raise


def verify_exploration(root):
    # All verification scripts run before install() finalises its backup / rollback transaction.
    for suite in ("riverside_test", "driving_test", "town_life_test", "tram_museum_test",
                  "bus_test", "sulgenau_test", "matte_access_test", "lauben_test", "welle_access_test",
                  "walks_test", "track_test", "finish_test", "region_stream_test",
                  "station_walk_test", "station_shell_test", "wander_detail_test",
                  "werdt_detail_test", "passage_walk_test", "altstadt_detail_test",
                  "phototour_test", "street_detail_test", "runtime_test",
                  "drive_dynamics_test", "street_routes_test", "oev_speed_test",
                  "hud_test", "roll_test", "fleet_test", "station_north_test",
                  "encounter_ai_test", "region_perf_test", "melee_camera_test", "traffic_grid_test",
                  "quartier_park_test", "nationalbibliothek_test", "flora_test", "weihergasse_test", "station_hall_test",
                  "first_response_test", "street_atmosphere_test",
                  "chaos_vehicles_test", "chaos_traffic_test", "fab_altstadt_test",
                  "fab_stadtleben_test", "fab_weiher_test", "bern_nord_fab_test",
                  "bern_sued_fab_test", "npc_city_test", "chaos_handling_test",
                  "melee_contact_test", "melee_trial_test", "vehicle_blast_test", "explosion_recovery_test",
                  "surface_finish_test", "interior_finish_test", "grass_finish_test", "lighting_finish_test"):
        run(root, "Tests/" + suite + ".py")


def run(root, *args):
    # An installed UE project may never have contained a copy of this tool.
    # Inspect the actual updater that supplied the changes, including during rollback checks.
    env = os.environ.copy()
    if args and args[0] in ("Tests/riverside_test.py", "Tests/street_atmosphere_test.py",
                           "Tests/lighting_finish_test.py"):
        env["SL_TEST_UPDATER"] = str(Path(__file__).resolve())
    subprocess.run([sys.executable, "-B", *args], cwd=root, env=env, check=True)


def local_fab_targets(folder):
    """Mirror the editor module's package list for the installed project only."""
    manifest = folder / "Source/Seekerland/SLFab.h"
    if not manifest.is_file():
        return set()
    entries = manifest.read_text(encoding="utf-8").split("OptionalPackages[] = {", 1)
    if len(entries) != 2:
        raise SystemExit("Ungültige optionale Paketliste in SLFab.h.")
    paths = re.findall(r'TEXT\("(/Game/[a-zA-Z0-9_/]+)"\)', entries[1].split("};", 1)[0])
    if not paths or len(paths) != len(set(paths)):
        raise SystemExit("Leere oder doppelte optionale Einträge in SLFab.h.")
    return {p for p in paths if (folder / "Content" / (p[6:] + ".uasset")).is_file()}


def cook_targets(folder):
    cfg = (folder/"Config/DefaultEditor.ini").read_text(encoding="utf-8-sig")
    targets = {line[5:].strip() for line in cfg.splitlines() if line.startswith("+Map=")}
    targets.add("/Game/Seekerland/Generated/Bern")
    targets.update(local_fab_targets(folder))
    for mesh in (folder/"Content/Seekerland/CityProps").glob("*.uasset"):
        if not mesh.name.startswith(("SM_", "M_Paint_")):
            continue
        targets.add("/Game/Seekerland/CityProps/"+mesh.stem)
    return targets


def check_inputs(root, source, engine):
    if sys.platform != "darwin":
        raise SystemExit("--mac ist für macOS bestimmt.")
    plugins = {p.stem: p.parent/"Content" for p in (root/"Plugins").rglob("*.uplugin")}
    bases = {"Engine": engine/"Content", "Game": root/"Content", **plugins}
    missing = []
    generated = {
        "/Game/Seekerland/Materials/M_Bern"+family+suffix
        for suffix,names in (("_V3",("Ufer","Gaskessel","Fahrbahn","Haustein","Becken")),
                             ("_V4",("Vorplatz","Hallenboden","Markierung","Trottoir","Fenstertiefe","Tramlack")),
                             ("_V5",("Aare","Gassen")))
        for family in names
    }
    for name in sorted(cook_targets(source)):
        mount, path = name.lstrip("/").split("/", 1)
        if name in generated:
            continue  # prepare-ground creates this before cooking.
        if mount not in bases or not any((bases[mount]/(path+ext)).is_file()
                                         for ext in (".uasset", ".umap")):
            missing.append(name)
    geo = root/"Content/Geo/Bern"
    for item in ("region.bin", "preview.bin", "crowns.bin", "manifest.json"):
        if not (geo/item).is_file() or not (geo/item).stat().st_size:
            missing.append(item)
    if missing:
        raise SystemExit("Fehlende Eingaben: " + ", ".join(missing))
    if hashlib.sha256((geo/"preview.bin").read_bytes()).hexdigest() != json.loads(
            (geo/"manifest.json").read_text(encoding="utf8"))["sha256"]:
        raise SystemExit("Die Karten-Prüfsumme stimmt nicht mit dem Manifest überein.")
    old = root/"Saved/StagedBuilds/Mac"
    footprint = sum(f.stat().st_size for f in old.rglob("*") if f.is_file() and not f.is_symlink())
    free = shutil.disk_usage(root).free
    print("Frei %.1f GiB, bisheriger Mac-Build %.1f GiB, ohne Archivkopie." %
          (free/2**30, footprint/2**30), flush=True)
    # UAT regenerates the stage. Do not count the old app as reclaimable.
    app = old/"Seekerland.app"
    previous = sum(f.stat().st_size for f in app.rglob("*") if f.is_file() and not f.is_symlink())
    return free, previous


def verify_stage(root, stage, targets, started, inputs_only=False):
    out = stage/"Mac"
    app = out/"Seekerland.app"
    exe = app/"Contents/MacOS/Seekerland"
    if app.resolve() != app or not os.access(exe, os.X_OK):
        raise SystemExit("Ausführbare App fehlt: " + str(exe))
    ref = root/"Saved/Cooked/Mac/Seekerland/Metadata/ReferencedSet.txt"
    if not ref.is_file() or ref.stat().st_mtime + 2 < started:
        raise SystemExit("Keine aktuelle Liste der aufbereiteten Assets.")
    cooked = {line.strip().casefold() for line in ref.read_text(encoding="utf-8-sig").splitlines()}
    missing = sorted(name for name in targets if name.casefold() not in cooked)
    manifest = out/"Manifest_UFSFiles_Mac.txt"
    staged = {line.split("\t")[0].replace("\\","/").casefold()
              for line in manifest.read_text(encoding="utf-8-sig").splitlines()}
    for path in ("Seekerland/Generated/Bern.umap", "Geo/Bern/region.bin",
                 "Geo/Bern/preview.bin", "Geo/Bern/crowns.bin", "Geo/Bern/manifest.json"):
        if ("Seekerland/Content/"+path).casefold() not in staged:
            missing.append(path)
    source = out/"Seekerland/Content/Paks"
    packs = source if inputs_only else app/"Contents/UE/Seekerland/Content/Paks"
    for name in ("Seekerland-Mac.pak", "Seekerland-Mac.utoc", "Seekerland-Mac.ucas", "global.utoc", "global.ucas"):
        f = packs/name
        if (not f.is_file() or not f.stat().st_size or not (source/name).is_file()
                or f.stat().st_size != (source/name).stat().st_size):
            missing.append(f.name)
    if missing:
        raise SystemExit("Paket unvollständig: " + ", ".join(missing))
    if inputs_only:
        return
    # Finder may mark the root of a newly generated bundle with FinderInfo.
    # Never strip quarantine, entitlements, or the signature. Only touch new output.
    if started > 0 and app.stat().st_mtime + 2 >= started and not app.is_symlink():
        attrs = subprocess.check_output(["/usr/bin/xattr", str(app)], text=True).splitlines()
        if "com.apple.FinderInfo" in attrs:
            subprocess.run(["/usr/bin/xattr", "-d", "com.apple.FinderInfo", str(app)], check=True)
    subprocess.run(["/usr/bin/codesign", "--verify", "--strict", str(app)], check=True)
    print("Mac-App geprüft", app, flush=True)
    return app


def clone_archive(src, dst):
    """APFS copy-on-write only. Never overwrite or fall back to a full copy."""
    import ctypes
    if dst.is_symlink() or src.resolve() != src or dst.resolve() != dst:
        raise SystemExit("Umgeleiteter Archivpfad.")
    stat = src.stat()
    if dst.parent.stat().st_dev != stat.st_dev:
        raise SystemExit("Quelle und Ziel müssen auf demselben APFS-Volume liegen.")
    if not dst.exists():
        clone = ctypes.CDLL(None, use_errno=True).clonefile
        clone.argtypes = (ctypes.c_char_p, ctypes.c_char_p, ctypes.c_int)
        clone.restype = ctypes.c_int
        if clone(os.fsencode(src), os.fsencode(dst), 0):
            err = ctypes.get_errno()
            raise OSError(err, os.strerror(err), str(dst))
        os.utime(dst, ns=(stat.st_atime_ns, stat.st_mtime_ns), follow_symlinks=False)
    current = dst.stat()
    if (not dst.is_file() or current.st_size != stat.st_size or
            current.st_mtime_ns != stat.st_mtime_ns or current.st_ino == stat.st_ino):
        raise SystemExit("Vorhandene Kopie weicht ab. Kein Überschreiben.")
    print("APFS-Kopie prüfen", dst.name, flush=True)
    subprocess.run(["/usr/bin/cmp", "-s", str(src), str(dst)], check=True)


def launch_mac(app, reit_test=False):
    if os.environ.get("SL_BUILD_ONLY") == "1" and not reit_test:
        print("Build ohne automatischen Spielstart.", flush=True)
        return
    args=["/usr/bin/open", "-n", str(app), "--args", "-windowed"]
    if reit_test:
        args += ["-SLReitTest", "-ResX=1600", "-ResY=900", "-NoSplash"]
        print("Reitschule und Quartiere · Fototour, dann Testlauf vom Bahnhof. WASD bricht den Test ab.",flush=True)
    subprocess.run(args, check=True)


def finish_mac(root, check=False, reit_test=False):
    # Resume only this project's latest completed cook after a failed Xcode copy.
    if sys.platform != "darwin":
        raise SystemExit("Nur auf macOS möglich.")
    plan(root, root)  # Only resume the exact installed source revision.
    log = max((root/"Builds").glob("Bern-Mac-*/Build.log"),
              key=lambda f: f.stat().st_mtime, default=None)
    if log is None or log.resolve() != log:
        raise SystemExit("Kein lokales Build-Protokoll gefunden.")
    started = log.stat().st_birthtime
    text = log.read_text(encoding="utf8", errors="replace")
    tail = text.partition("STAGE COMMAND STARTED")[2]
    if ("COOK COMMAND COMPLETED" not in text or "** BUILD SUCCEEDED **" in tail or "AutomationTool exiting with ExitCode=" not in tail
            or "run UnrealPak, ExitCode=0" not in tail or "** BUILD FAILED **" not in tail
            or not any("Seekerland-Mac.ucas." in line and "No space left on device" in line
                       for line in tail.splitlines())):
        raise SystemExit("Kein abgeschlossener Build mit diesem Kopierfehler.")
    stage = root/"Saved/StagedBuilds"
    out = stage/"Mac"
    app = out/"Seekerland.app"
    workspace = root/"Intermediate/ProjectFiles/Seekerland_Mac_Seekerland.xcworkspace"
    developer = Path("/Applications/Xcode.app/Contents/Developer")
    xcode = developer/"usr/bin/xcodebuild"
    rel = Path("Seekerland/Content/Paks/Seekerland-Mac.ucas")
    src, dst = out/rel, app/"Contents/UE"/rel
    if (out.resolve() != out or not workspace.is_dir() or workspace.resolve() != workspace or not xcode.is_file()
            or not dst.parent.is_dir() or not os.access(app/"Contents/MacOS/Seekerland", os.X_OK)
            or (app/"Contents/_CodeSignature").exists() or any(f.is_symlink() for f in out.rglob("*"))
            or any(dst.parent.glob(".Seekerland-Mac.ucas.*"))):
        raise SystemExit("Xcode-Projekt oder unvollständige App prüfen. Läuft noch eine Kopie?")
    # Xcode synchronizes with --delete: refuse stray files in the generated bundle.
    ue = app/"Contents/UE"
    if any(not (out/f.relative_to(ue)).exists() for f in ue.rglob("*")):
        raise SystemExit("Zusätzliche Dateien in der App. Synchronisation gestoppt.")
    if dst.exists() and (dst.stat().st_size != src.stat().st_size or
                         dst.stat().st_mtime_ns != src.stat().st_mtime_ns):
        raise SystemExit("Abweichendes Zielarchiv. Kein Überschreiben.")
    for f in (src, src.with_suffix(".utoc"), src.with_suffix(".pak"),
              src.with_name("global.ucas"), src.with_name("global.utoc"),
              out/"Manifest_UFSFiles_Mac.txt", app/"Contents/Info.plist",
              root/"Saved/Cooked/Mac/Seekerland/Metadata/ReferencedSet.txt"):
        if (f.resolve() != f or not f.is_file() or not f.stat().st_size or
                not started-2 <= f.stat().st_mtime <= log.stat().st_mtime+2):
            raise SystemExit(f"Fehlende oder veraltete Build-Datei: {f.name}")
    targets = cook_targets(root)
    verify_stage(root, stage, targets, started, inputs_only=True)
    print(f"{len(targets)} Ziele, Bern-Geodaten und {src.stat().st_size/2**30:.2f} GiB Archiv geprüft.", flush=True)
    args = [str(xcode), "build", "-workspace", str(workspace), "-scheme", "Seekerland",
            "-configuration", "Development", "-destination", "generic/platform=macOS",
            "CODE_SIGN_ALLOW_ENTITLEMENTS_MODIFICATION=YES", "SYMROOT="+str(stage),
            "EFFECTIVE_PLATFORM_NAME=Mac", "UE_OVERRIDE_STAGE_DIR="+str(out),
            "UE_XCODE_BUILD_MODE=Stage", "-hideShellScriptEnvironment"]
    if check:
        return
    clone_archive(src, dst)
    # The generated rsync -a step skips the matching clone by size and timestamp.
    env = dict(os.environ, DEVELOPER_DIR=str(developer), UBT_NO_POST_DEPLOY="true",
               UE_SKIP_STAGEDDATA_SYNC="0")
    path = log.parent/("Finish-"+str(time.time_ns())+".log")
    print("Xcode-Abschluss", path, flush=True)
    with path.open("x", encoding="utf8") as report:
        with subprocess.Popen(args, cwd=root, env=env, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, text=True, errors="replace") as proc:
            for line in proc.stdout:
                report.write(line)
                report.flush()
                print(line, end="", flush=True)
            if proc.wait():
                raise SystemExit(f"Xcode-Abschluss fehlgeschlagen. Siehe {path}")
    app = verify_stage(root, stage, targets, started)
    launch_mac(app, reit_test)


def package_mac(root, engine, reit_test=False):
    builds = root/"Builds"
    if builds.resolve() != builds:
        raise SystemExit("Bitte den Ausgabeordner Builds prüfen.")
    builds.mkdir(exist_ok=True)
    stage = root/"Saved/StagedBuilds"
    old = stage/"Mac/Seekerland.app"
    if old.resolve() != old or (old.exists() and not old.is_dir()):
        raise SystemExit("Unerwarteter Pfad für die bisherige App.")
    logs = Path(mkdtemp(prefix="Bern-Mac-", dir=str(builds)))
    if old.exists():
        previous = logs/"Vorherige Version"
        previous.mkdir()
        old.rename(previous/old.name)
        print("Bisherige App gesichert", previous/old.name, flush=True)
    args = ["/bin/bash", str(engine/"Build/BatchFiles/RunUAT.sh"), "BuildCookRun",
            "-project="+str(root/"Seekerland.uproject"), "-platform=Mac",
            "-clientconfig=Development", "-target=Seekerland",
            "-map=/Game/Seekerland/Generated/Bern", "-build", "-cook", "-stage",
            "-pak", "-iostore", "-compressed", "-nop4", "-unattended",
            "-stagingdirectory="+str(stage)]
    print("Neuer Mac-Build", stage, "Protokoll", logs/"Build.log", flush=True)
    started = time.time()
    env = os.environ.copy()
    env.setdefault("DEVELOPER_DIR", "/Applications/Xcode.app/Contents/Developer")
    with (logs/"Build.log").open("w", encoding="utf8") as log:
        with subprocess.Popen(args, cwd=root, env=env, stdout=subprocess.PIPE,
                              stderr=subprocess.STDOUT, text=True, errors="replace") as proc:
            for line in proc.stdout:
                log.write(line)
                log.flush()
                print(line, end="", flush=True)
            if proc.wait():
                raise SystemExit("Build fehlgeschlagen. Protokoll " + str(logs/"Build.log"))
    # UAT may return zero despite a nested Xcode failure. Never open a partial bundle.
    stage_text = (logs/"Build.log").read_text(errors="replace").partition("STAGE COMMAND STARTED")[2]
    if "** BUILD FAILED **" in stage_text and "** BUILD SUCCEEDED **" not in stage_text:
        if "No space left on device" in stage_text:
            return finish_mac(root, reit_test=reit_test)
        raise SystemExit("Xcode-Fehler. Siehe " + str(logs/"Build.log"))
    app = verify_stage(root, stage, cook_targets(root), started)
    launch_mac(app, reit_test)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    mode = parser.add_mutually_exclusive_group()
    mode.add_argument("--check", action="store_true")
    mode.add_argument("--install-only", action="store_true")
    parser.add_argument("--mac", action="store_true", help="Eigenständige Mac-App erstellen und öffnen")
    parser.add_argument("--finish-mac", action="store_true", help="Nach Platzmangel nur Xcode abschliessen")
    parser.add_argument("--reit-test",action="store_true",help="Nach dem Mac-Build Reitschule testen und fotografieren")
    parser.add_argument("--city-props", action="store_true",
                        help="Geprüfte lokale Fab-Pakete für Stadtmöbel, Graffiti, Bahn und Beton importieren")
    args = parser.parse_args()
    # Process only known local archives. The importer verifies each digest
    # independently, never downloads a replacement or overwrites a package.
    if args.city_props or (args.mac and not args.check and any(
            (Path.home()/"Downloads"/name).is_file() for name in (
                "citydecalpack_v20_vol_graffiti.zip", "broken_cement_bollard_sdhxp_mid.zip",
                "freesubwaystationprops_fbx.zip", "citydecalpack_v20_fab_freesampler.zip",
                "freesurfacedecals5pack.unitypackage"))):
        os.environ["SL_CITY_PROPS"] = "1"
    if args.reit_test and not args.mac:
        parser.error("--reit-test benötigt --mac.")
    if args.finish_mac and (args.install_only or args.mac):
        parser.error("--finish-mac ist nur mit --check kombinierbar.")
    if args.mac and args.install_only:
        parser.error("--mac und --install-only schliessen sich aus.")
    source = Path(__file__).resolve().parents[1]
    root = Path.cwd().resolve()
    if not (root/"Seekerland.uproject").is_file() or not (root/"Content/Seekerland/Generated/Bern.umap").is_file():
        raise SystemExit("Im bestehenden Unreal-Projekt Seekerland ausführen.")
    if args.finish_mac:
        return finish_mac(root, args.check)
    changes = plan(source, root)
    print("Zu aktualisierende Dateien", len(changes), flush=True)
    if args.mac:
        engine = Path(os.environ.get("UE_ROOT", "/Users/Shared/Epic Games/UE_5.9"))/"Engine"
        free, previous = check_inputs(root, source, engine)
        if not args.check:
            stage = root/"Saved/StagedBuilds/Mac"
            archive = Path("Seekerland/Content/Paks/Seekerland-Mac.ucas")
            if ((stage/"Seekerland.app").exists() and (stage/archive).is_file()
                    and not (stage/"Seekerland.app/Contents/UE"/archive).is_file()):
                raise SystemExit("Unvollständige App. Zuerst --finish-mac --check verwenden.")
        if not args.check and free <= previous:
            raise SystemExit("Weniger Platz frei als die bisherige App benötigt.")
    if args.check:
        return
    if not args.install_only:
        run(root, "Tools/studio.py", "doctor")
    if changes:
        install(source, root, changes)
    else:
        verify_exploration(root)
    if args.install_only:
        print("Quellcode und Tests aktuell. Kein Build gestartet.", flush=True)
        return
    if args.reit_test or args.mac:
        # GitHub ZIP modification times can predate the last successful compilation.
        # Refresh affected translation units without clearing caches.
        for name in ("SLField.cpp", "SLRunner.cpp", "SLChaosCar.cpp", "SLAutomation.cpp", "Seekerland.cpp"):
            src = root/"Source"/"Seekerland"/name
            if digest(src) != FILES[str(src.relative_to(root))][1]:
                raise SystemExit("Geänderter Quelltext vor Build: "+name)
            os.utime(src, None)
    run(root, "Tools/studio.py", "compile")
    run(root, "Tools/studio.py", "prepare-ground")
    if args.mac:
        package_mac(root, engine, args.reit_test)
    else:
        run(root, "Tools/studio.py", "solo")


if __name__ == "__main__":
    main()

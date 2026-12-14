# NDN Android - Guia de build do protótipo

Este guia assume Unreal Engine 5.4 instalado na sua máquina. Ajuste a versão em `NDN.uproject` (`EngineAssociation`) se usar outra.

## 1. Preparar o ambiente

1. Instale o Unreal Engine 5.4 pelo Epic Games Launcher.
2. Instale o Android Studio com:
   - Android SDK Platform 34
   - NDK r25b ou superior (o Unreal indica a versão exata no Setup do Android)
   - Build Tools
3. No Unreal: Edit > Editor Preferences > Android. Aponte para o SDK, NDK e JDK que o Setup detectar.
4. Rode o Setup do Android pelo Launcher, se o Unreal pedir.

## 2. Abrir o projeto

1. Copie a pasta `NDN_Android` para um caminho sem espaços.
2. Dê dois cliques em `NDN.uproject`. Se pedir para compilar o módulo `NDN`, aceite.
3. Se houver erros de compilação, cole a mensagem completa do Output Log.

## 3. Configurar o projeto para Android

Em Edit > Project Settings > Platforms > Android:

- Minimum SDK Version: 29
- Target SDK Version: 34
- Build > Support arm64 (ARM64): ligado. Desligue armv7 e x86 para o protótipo.
- Support Vulkan: ligado. Desligue OpenGL ES.
- Package Game Data Inside .apk: ligado (mais simples para teste).
- Android Package Name: `com.seunome.ndn` (troque pelo seu).

Em Edit > Project Settings > Maps & Modes:

- Default GameMode: crie um GameMode Blueprint que use `NdnMobileCharacter` como Default Pawn.

## 4. Criar o mapa de teste

1. File > New Level > Empty Level. Salve como `Content/Maps/TestArena`.
2. Adicione um plano grande (Floor) e alguns cubos como obstáculos.
3. Adicione uma Player Start.
4. Adicione um ator com o componente `NdnPerformanceProbe` para os testes de desempenho.

## 5. Criar o widget de controles

1. Content Browser > Add > User Interface > Widget Blueprint. Nome: `WBP_TouchControls`.
2. Em Class Settings, mude o Parent Class para `NdnTouchControlsWidget`.
3. Crie um Canvas Panel que ocupe a tela inteira (Anchors: fill).
4. Adicione três botões com estes nomes exatos (o C++ liga por nome):
   - `JumpButton`
   - `SprintButton`
   - `InteractButton`
5. Posicione os botões no canto inferior direito, com tamanho mínimo de 96 px para o toque.
6. No Level Blueprint do `TestArena`, em Event BeginPlay: Create Widget (`WBP_TouchControls`) > Add to Viewport.

## 6. Testar no PC antes do celular

1. Clique em Play no editor. O teste de mouse já funciona como sanity check.
2. O joystick por toque não funciona com o mouse. Para validar no PC, use Play in Mobile Preview (Settings do Play) ou teste direto no aparelho.

## 7. Gerar o APK

1. File > Package Project > Android > Android (ASTC).
2. Escolha uma pasta de saída.
3. Para instalar direto no celular com a depuração USB ativada:
   - Rode `adb devices` para confirmar que o aparelho aparece.
   - Rode `adb install -r caminho/para/NDN.apk`.

## 8. Teste de desempenho em aparelho

1. Instale o APK num aparelho de faixa baixa, média e alta.
2. Entre no `TestArena`, ande pelo mapa por 3 minutos e deixe o `NdnPerformanceProbe` rodar.
3. Recupere o CSV em `Saved/Profiling` (use o Device Manager ou `adb pull`).
4. Registre o aparelho, o tier escolhido e a média de FPS. Se o tier Baixo ficar abaixo de 30 FPS, ajuste os valores em `NdnQualityProfiles.cpp`.

## Problemas comuns

- **Erro sobre NDK ou SDK:** confira as versões no Setup do Android e reinicie o Unreal.
- **Botões não respondem:** confirme que os nomes dos widgets batem com os do C++.
- **Câmera não gira:** confirme que o `NdnMobileCharacter` é o Default Pawn.
- **Build lento:** use Development no editor e Shipping só para o APK final.

# Nada de Novo no Front 0.3 — Gerar o APK (Android)

Este projeto já contém o jogo empacotado para Android (Capacitor). Para gerar o APK,
é preciso compilar no seu computador, porque o Android SDK é grande e precisa de download.

## Requisitos
- Android Studio (versão recente), que já instala o Android SDK e o JDK.
- Conexão com a internet na primeira compilação (para baixar o Gradle e as dependências).

## Passos
1. Extraia esta pasta.
2. Abra o Android Studio e escolha **Open**, selecionando a pasta `android` (dentro desta pasta).
3. Aguarde o "Gradle sync" terminar.
4. Para testar direto no celular: ative a **Depuração USB** no Android e clique em ▶ Run.
5. Para gerar o APK instalável: **Build > Build Bundle(s) / APK(s) > Build APK(s)**.
   O arquivo fica em `android/app/build/outputs/apk/debug/app-debug.apk`.
6. Copie o `app-debug.apk` para o celular e instale (é preciso permitir "instalar apps desconhecidos").

## Gerar pelo GitHub Actions

O workflow **Android CI** também pode gerar o APK: acesse **Actions > Android CI > Run workflow**.
Quando a execução terminar, baixe o artefato `nada-de-novo-debug-apk`; ele contém o `app-debug.apk`.
O workflow também executa automaticamente em pushes e pull requests para `main`.

## Observações
- O APK gerado é de **depuração** (debug). Para publicar na Play Store, é preciso um APK/AAB
  **assinado** (Build > Generate Signed Bundle / APK) e um `targetSdk` atual, exigido pela loja.
- O jogo roda em paisagem (landscape).
- O multiplayer usa o servidor público do PeerJS, então precisa de internet.
- Os dados (progresso, histórico, conquistas) são salvos no próprio aparelho.
- Ao alterar o jogo, atualize `www/index.html` e rode `npx cap sync android` antes de recompilar.

# Gerar o APK pelo GitHub (sem Android Studio)

O arquivo `.github/workflows/build-apk.yml` compila o APK automaticamente
nos servidores do GitHub a cada envio para a branch `main`.

## 1. Criar o repositório
1. Entre em github.com e clique em **New repository**.
2. Dê um nome (ex.: `nada-de-novo-no-front`) e deixe **Private** se quiser.
3. Não marque README, .gitignore nem licença (o projeto já tem os arquivos).

## 2. Enviar os arquivos
Extraia este zip e, dentro da pasta extraída, rode:

    git init
    git add .
    git commit -m "Nada de Novo no Front 0.4"
    git branch -M main
    git remote add origin https://github.com/SEU-USUARIO/NOME-DO-REPO.git
    git push -u origin main

(Substitua a URL pela do seu repositório. Se o git pedir login, use um token de acesso pessoal
no lugar da senha.)

## 3. Baixar o APK
1. No repositório, abra a aba **Actions**.
2. Clique em **Build APK** e aguarde o job terminar (uns 5 a 10 minutos na primeira vez).
3. Abra a execução concluída e, em **Artifacts**, baixe `nada-de-novo-no-front-apk`.
4. Descompacte e instale `app-debug.apk` no celular (é preciso permitir apps desconhecidos).

Também é possível rodar manualmente: **Actions > Build APK > Run workflow**.

## Observações
- O APK é de depuração. Para a Play Store, é preciso assiná-lo (chave de release) e atualizar o targetSdk.
- Cada novo envio para `main` gera um APK novo.

# Media Downloader

A SDL3 desktop app for downloading audio, videos, and playlists with yt-dlp.

#

<img width="946" height="712" alt="image" src="https://github.com/user-attachments/assets/c3b97d7b-b1b6-4c85-a0ec-39a6c6c9445a" />

#

## Linux

Install SDL3, SDL3_image and SDL3_ttf development packages (3.2 or newer), yt-dlp, and FFmpeg. 

### Examples:
#### Debian or based distro:

```sh
sudo apt install build-essential pkg-config libsdl3-dev libsdl3-image-dev libsdl3-ttf-dev yt-dlp ffmpeg
make run
```

#### Arch or based distro:

```sh
sudo pacman -S base-devel sdl3 sdl3_image sdl3_ttf yt-dlp ffmpeg
make run
```

## Windows

1. Install [w64devkit](https://github.com/skeeto/w64devkit/releases) and add its `bin` directory to your user PATH.
2. Download the MinGW development archives (3.2 or newer) for [SDL3](https://github.com/libsdl-org/SDL/releases), [SDL3_image](https://github.com/libsdl-org/SDL_image/releases), and [SDL3_ttf](https://github.com/libsdl-org/SDL_ttf/releases). From each archive, merge the `include`, `lib`, and `bin` folders under `x86_64-w64-mingw32` into `%USERPROFILE%\.local`. Add `%USERPROFILE%\.local\bin` to your user PATH.
3. Install [yt-dlp](https://github.com/yt-dlp/yt-dlp/releases) and [FFmpeg](https://ffmpeg.org/download.html), including ffprobe. Their executables can go in the same `bin` folder.
4. Open a new terminal in the project folder and run `make`. Double-click `media_downloader.exe` to launch it.

For a different SDL installation, use `make SDL_PREFIX="C:/path/to/SDL"` and add that installation's `bin` to PATH.



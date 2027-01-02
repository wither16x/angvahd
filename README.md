# Angvahd

![banner](/assets/banner.png)

*Peace reigned in the Kingdom of Erda for centuries. But one day, the most feared creature of all times got revived. It has gotten many names across the time, but most people call him Almoth, the Demon King. He invaded Erda with his dark army, and defeated Naeth, the last Human king of Erda. Almoth stole his crown and his throne and proclaimed himself king of Erda. Naeth fled, escorted by a few soldiers...*

> [!WARNING]
> The game is under **active development** and is absolutely not finished yet!

## Quick introduction

In this game, you play as Naeth, the fallen king of Erda. Starting from scratch, forced to hide your identity as Almoth put a price on your head, your goal is to make your way back to the Castle of Erda, today named **Angvahd**, the Dark Fortress, and kill Almoth.

## Goals

The game aims to be a **3d open-world singleplayer RPG** with a deep lore (I already wrote it down on a notebook).

It will also remain free, open-source and free from AI slop.

## Techincal info

The game is written in **C23** and uses **Raylib 6** as its main library.

## Contributing

The contributing guide can be found [here](/CONTRIBUTING.md).

## Building

> [!IMPORTANT]
> If your goal is only to play the game, you may want to download a [release](https://github.com/wither16x/angvahd/releases) instead.
> You can also get the game on itch.io using [this link](https://wither16x.itch.io/angvahd).

### Prerequisites

* clang and lld
* make

### Step 1

Clone this repository.

```sh
git clone https://github.com/wither16x/angvahd
```

### Step 2

Get the dependencies.

```sh
./scripts/get-deps
```

### Step 3

Build the source code.

```sh
make
```

The default build type is `debug`. If you prefer a release build, do

```sh
make BUILD_TYPE=release
```

## Running

To run the game, you need to [build](#building) it first. Once it's done, run

```sh
make run # change BUILD_TYPE if needed
```
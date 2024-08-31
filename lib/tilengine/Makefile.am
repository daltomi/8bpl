# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

AM_CPPFLAGS = -I$(top_srcdir)/lib/tilengine/include

noinst_LIBRARIES = libtilengine.a

libtilengine_a_CFLAGS = -std=c99 -msse2				\
						-Wno-unused-parameter 		\
						-Wno-unused-function  		\
						-Wno-unused-variable  		\
						-Wno-pedantic		  		\
					    -Wno-unused-result	  		\
					    -Wno-format-truncation

libtilengine_a_SOURCES =	\
	include/Tilengine.h		\
	src/aes.c				\
	src/aes.h				\
	src/Animation.c			\
	src/Animation.h			\
	src/Base64.c			\
	src/Base64.h			\
	src/Bitmap.c			\
	src/Bitmap.h			\
	src/Blitters.c			\
	src/Blitters.h			\
	src/cJSON.c				\
	src/cJSON.h				\
	src/crc32.c				\
	src/crc32.h				\
	src/crt.c				\
	src/crt.h				\
	src/Debug.h				\
	src/DIB.h				\
	src/Draw.c				\
	src/Draw.h				\
	src/Engine.h			\
	src/Layer.c				\
	src/Layer.h				\
	src/List.c				\
	src/List.h				\
	src/LoadBitmap.c		\
	src/LoadFile.c			\
	src/LoadFile.h			\
	src/LoadPalette.c		\
	src/LoadSequencePack.c	\
	src/LoadSpriteset.c		\
	src/LoadTilemap.c		\
	src/LoadTileset.c		\
	src/LoadTMX.c			\
	src/LoadTMX.h			\
	src/Math2D.c			\
	src/Math2D.h			\
	src/md5.c				\
	src/md5.h				\
	src/Object.c			\
	src/Object.h			\
	src/ObjectList.c		\
	src/ObjectList.h		\
	src/Palette.c			\
	src/Palette.h			\
	src/ResourcePacker.c	\
	src/ResPack.h			\
	src/Sequence.c			\
	src/Sequence.h			\
	src/SequencePack.c		\
	src/SequencePack.h		\
	src/simplexml.c			\
	src/simplexml.h			\
	src/Sprite.c			\
	src/Sprite.h			\
	src/Spriteset.c			\
	src/Spriteset.h			\
	src/Tables.c			\
	src/Tables.h			\
	src/Test.c				\
	src/Tilemap.c			\
	src/Tilemap.h			\
	src/Tilengine.c			\
	src/Tileset.c			\
	src/Tileset.h			\
	src/Window.c			\
	src/World.c

EXTRA_DIST=Tilengine.h.patch Window.c.patch

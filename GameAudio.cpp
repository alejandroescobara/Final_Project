#include "GameAudio.h"

#include <QMediaPlayer>
#include <QUrl>
#include <QtGlobal>
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#else
#include <QMediaContent>
#endif

GameAudio::GameAudio() {
  initializeVoices(damageVoices, "qrc:/assets/player_damage.mp3", 0.60f);
  initializeVoices(attackVoices, "qrc:/assets/player_attack.mp3", 0.48f);

  backgroundMusic.player = std::make_unique<QMediaPlayer>();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
  backgroundMusic.output = std::make_unique<QAudioOutput>();
  backgroundMusic.output->setVolume(0.32f);
  backgroundMusic.player->setAudioOutput(backgroundMusic.output.get());
  backgroundMusic.player->setSource(
      QUrl(QStringLiteral("qrc:/assets/final_song.mp3")));
#else
  backgroundMusic.player->setVolume(32);
  backgroundMusic.player->setMedia(
      QMediaContent(QUrl(QStringLiteral("qrc:/assets/final_song.mp3"))));
#endif
  backgroundMusic.player->setLoops(QMediaPlayer::Infinite);
}

GameAudio::~GameAudio() = default;

void GameAudio::initializeVoices(std::array<Voice, voiceCount>& voices,
                                 const char* resourcePath,
                                 float volume) {
  for (Voice& voice : voices) {
    voice.player = std::make_unique<QMediaPlayer>();
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    voice.output = std::make_unique<QAudioOutput>();
    voice.output->setVolume(volume);
    voice.player->setAudioOutput(voice.output.get());
    voice.player->setSource(QUrl(QString::fromUtf8(resourcePath)));
#else
    voice.player->setVolume(static_cast<int>(volume * 100.0f));
    voice.player->setMedia(QMediaContent(QUrl(QString::fromUtf8(resourcePath))));
#endif
  }
}

void GameAudio::play(std::array<Voice, voiceCount>& voices, int& nextVoice) {
  Voice& voice = voices[nextVoice];
  nextVoice = (nextVoice + 1) % voiceCount;
  voice.player->setPosition(0);
  voice.player->play();
}

void GameAudio::playDamage() {
  play(damageVoices, nextDamageVoice);
}

void GameAudio::playSharedParrySuccess() {
  static std::array<Voice, voiceCount> voices;
  static int nextVoice = 0;
  static bool initialized = false;
  if (!initialized) {
    initializeVoices(voices, "qrc:/assets/otoniel_parry.mp3", 0.50f);
    initialized = true;
  }
  play(voices, nextVoice);
}
void GameAudio::playAttack() {
  play(attackVoices, nextAttackVoice);
}

void GameAudio::playBackgroundMusic() {
  if (backgroundMusic.player) {
    backgroundMusic.player->play();
  }
}

void GameAudio::stopBackgroundMusic() {
  if (backgroundMusic.player) {
    backgroundMusic.player->stop();
  }
}

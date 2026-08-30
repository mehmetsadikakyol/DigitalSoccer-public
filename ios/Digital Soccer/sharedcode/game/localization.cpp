#include "localization.h"

static Language gCurrentLanguage = LANG_EN;

Language languageFromCode(const std::string& code)
{
	if (code == "fr") return LANG_FR;
	if (code == "de") return LANG_DE;
	if (code == "it") return LANG_IT;
	if (code == "es") return LANG_ES;
	if (code == "pt") return LANG_PT_BR;
	if (code == "ru") return LANG_RU;
	if (code == "tr") return LANG_TR;
	return LANG_EN;
}

void setLanguage(Language lang)
{
	gCurrentLanguage = lang;
}

Language getLanguage()
{
	return gCurrentLanguage;
}

// One row per string, one column per Language (order must match the Language enum:
// EN, FR, DE, IT, ES, PT_BR, RU, TR).
static const char* const kStringTable[STR_COUNT][LANG_COUNT] = {
	/* STR_EASY   */ { "Easy",   "Facile",  "Einfach", "Facile",  "Fácil",  "Fácil",  "Легко",   "Kolay" },
	/* STR_MEDIUM */ { "Medium", "Moyen",   "Mittel",  "Medio",   "Medio",  "Médio",  "Средне",  "Orta" },
	/* STR_HARD   */ { "Hard",   "Difficile","Schwer", "Difficile","Difícil","Difícil","Сложно", "Zor" },

	/* STR_INSTALL_FREE_GAME */ { "Install a free game?", "Installer un jeu gratuit ?", "Ein kostenloses Spiel installieren?", "Installare un gioco gratuito?", "¿Instalar un juego gratis?", "Instalar um jogo grátis?", "Установить бесплатную игру?", "Ücretsiz bir oyun yükle?" },
	/* STR_EXIT_FROM_GAME */ { "Exit from game?", "Quitter le jeu ?", "Spiel verlassen?", "Uscire dal gioco?", "¿Salir del juego?", "Sair do jogo?", "Выйти из игры?", "Oyundan çık?" },
	/* STR_PLAY */ { "Play", "Jouer", "Spielen", "Gioca", "Jugar", "Jogar", "Играть", "Oyna" },
	/* STR_OTHER_GAMES */ { "Other Games", "Autres jeux", "Andere Spiele", "Altri giochi", "Otros juegos", "Outros jogos", "Другие игры", "Diğer Oyunlar" },
	/* STR_BEST_GOALS */ { "Best Goals", "Meilleurs buts", "Beste Tore", "Migliori gol", "Mejores goles", "Melhores gols", "Лучшие голы", "En İyi Goller" },
	/* STR_PROFILE */ { "Profile", "Profil", "Profil", "Profilo", "Perfil", "Perfil", "Профиль", "Profil" },
	/* STR_YES */ { "Yes", "Oui", "Ja", "Sì", "Sí", "Sim", "Да", "Evet" },
	/* STR_NO */ { "No", "Non", "Nein", "No", "No", "Não", "Нет", "Hayır" },
	/* STR_NOT_NOW */ { "Not now", "Pas maintenant", "Nicht jetzt", "Non ora", "Ahora no", "Agora não", "Не сейчас", "Şimdi değil" },
	/* STR_OK */ { "Ok", "OK", "OK", "OK", "OK", "OK", "ОК", "Tamam" },
	/* STR_SEE_YOU_LATER */ { "See you later, Soccer Hero!", "À bientôt, héros du foot !", "Bis bald, Fußballheld!", "A presto, eroe del calcio!", "¡Hasta pronto, héroe del fútbol!", "Até logo, herói do futebol!", "До встречи, футбольный герой!", "Görüşürüz, Futbol Kahramanı!" },
	/* STR_ACHIEVEMENTS */ { "Achievements", "Succès", "Erfolge", "Obiettivi", "Logros", "Conquistas", "Достижения", "Başarımlar" },
	/* STR_LEADERBOARDS */ { "Leaderboards", "Classements", "Bestenlisten", "Classifiche", "Clasificaciones", "Classificações", "Таблицы лидеров", "Skor Tabloları" },
	/* STR_CLOUD_SAVED_GAMES */ { "iCloud Saved Games  <<  ", "iCloud Parties sauvegardées  <<  ", "iCloud Gespeicherte Spiele  <<  ", "iCloud Partite salvate  <<  ", "iCloud Partidas guardadas  <<  ", "iCloud Jogos salvos  <<  ", "iCloud Сохранённые игры  <<  ", "iCloud Kayıtlı Oyunlar  <<  " },
	/* STR_NEW_SAVE */ { "New Save", "Nouvelle sauvegarde", "Neuer Spielstand", "Nuovo salvataggio", "Nueva partida", "Novo salvamento", "Новое сохранение", "Yeni Kayıt" },
	/* STR_LOAD */ { "Load", "Charger", "Laden", "Carica", "Cargar", "Carregar", "Загрузить", "Yükle" },
	/* STR_DAILY_BONUS */ { "Daily Bonus", "Bonus quotidien", "Täglicher Bonus", "Bonus giornaliero", "Bono diario", "Bônus diário", "Ежедневный бонус", "Günlük Bonus" },
	/* STR_COLLECT */ { "Collect", "Récupérer", "Abholen", "Ritira", "Recoger", "Coletar", "Забрать", "Topla" },
	/* STR_LIKE */ { "Like", "J'aime", "Gefällt mir", "Mi piace", "Me gusta", "Curtir", "Нравится", "Beğen" },
	/* STR_FOLLOW */ { "Follow", "Suivre", "Folgen", "Segui", "Seguir", "Seguir", "Подписаться", "Takip Et" },
	/* STR_SUBSCRIBE */ { "Subscribe", "S'abonner", "Abonnieren", "Iscriviti", "Suscribirse", "Inscrever-se", "Подписаться", "Abone Ol" },
	/* STR_WATCH */ { "Watch", "Regarder", "Ansehen", "Guarda", "Ver", "Assistir", "Смотреть", "İzle" },

	/* STR_DISTANCE_PREFIX */ { "Distance : ", "Distance : ", "Entfernung : ", "Distanza : ", "Distancia : ", "Distância : ", "Дистанция : ", "Mesafe : " },
	/* STR_DIFFICULTY_PREFIX */ { "Difficulty : ", "Difficulté : ", "Schwierigkeit : ", "Difficoltà : ", "Dificultad : ", "Dificuldade : ", "Сложность : ", "Zorluk : " },
	/* STR_UNKNOWN */ { "Unknown", "Inconnu", "Unbekannt", "Sconosciuto", "Desconocido", "Desconhecido", "Неизвестно", "Bilinmiyor" },
	/* STR_STAGE_PREFIX */ { "Stage : ", "Étape : ", "Etappe : ", "Fase : ", "Etapa : ", "Etapa : ", "Этап : ", "Aşama : " },
	/* STR_MULTIPLAYER_POINTS_PREFIX */ { "Your Multiplayer Points : ", "Vos points multijoueur : ", "Deine Mehrspieler-Punkte : ", "I tuoi punti multiplayer : ", "Tus puntos multijugador : ", "Seus pontos multiplayer : ", "Ваши очки в мультиплеере : ", "Çok Oyunculu Puanın : " },
	/* STR_BEST_RECORD_PREFIX */ { "Your Best Record : ", "Votre meilleur record : ", "Dein Bestrekord : ", "Il tuo miglior record : ", "Tu mejor récord : ", "Seu melhor recorde : ", "Ваш лучший результат : ", "En İyi Rekorun : " },
	/* STR_CANT_START_MULTIPLAYER */ { "Can't start multiplayer game !", "Impossible de démarrer la partie multijoueur !", "Mehrspielerspiel konnte nicht gestartet werden!", "Impossibile avviare la partita multiplayer!", "¡No se pudo iniciar la partida multijugador!", "Não foi possível iniciar a partida multiplayer!", "Не удалось начать мультиплеерную игру!", "Çok oyunculu oyun başlatılamadı!" },
	/* STR_PLEASE_TRY_AGAIN_LATER */ { "Please try again later.", "Veuillez réessayer plus tard.", "Bitte versuche es später erneut.", "Riprova più tardi.", "Inténtalo de nuevo más tarde.", "Tente novamente mais tarde.", "Пожалуйста, попробуйте позже.", "Lütfen daha sonra tekrar deneyin." },
	/* STR_AUTO_MATCH */ { "Auto Match", "Match auto", "Auto-Match", "Abbinamento automatico", "Emparejamiento automático", "Partida automática", "Автопоиск", "Otomatik Eşleşme" },
	/* STR_INVITE */ { "Invite", "Inviter", "Einladen", "Invita", "Invitar", "Convidar", "Пригласить", "Davet Et" },
	/* STR_ALL_STAGES */ { "All Stages", "Toutes les étapes", "Alle Etappen", "Tutte le fasi", "Todas las etapas", "Todas as etapas", "Все этапы", "Tüm Aşamalar" },
	/* STR_COMPLETED */ { "Completed!", "Terminé !", "Abgeschlossen!", "Completato!", "¡Completado!", "Concluído!", "Завершено!", "Tamamlandı!" },
	/* STR_TOURNAMENT */ { "Tournament", "Tournoi", "Turnier", "Torneo", "Torneo", "Torneio", "Турнир", "Turnuva" },
	/* STR_MULTI_PLAYER */ { "Multi Player", "Multijoueur", "Mehrspieler", "Multiplayer", "Multijugador", "Multiplayer", "Мультиплеер", "Çok Oyunculu" },
	/* STR_SURVIVAL */ { "Survival", "Survie", "Überleben", "Sopravvivenza", "Supervivencia", "Sobrevivência", "Выживание", "Hayatta Kalma" },
	/* STR_WALL_KICK */ { "Wall Kick", "Tir au mur", "Wandschuss", "Tiro al muro", "Tiro a la pared", "Chute na parede", "Удар в стену", "Duvar Şutu" },
	/* STR_RANDOM_SHOOTS */ { "Random Shoots", "Tirs aléatoires", "Zufällige Schüsse", "Tiri casuali", "Tiros aleatorios", "Chutes aleatórios", "Случайные удары", "Rastgele Şutlar" },
	/* STR_HIT_TARGETS */ { "Hit Targets", "Cibles à toucher", "Ziele treffen", "Colpisci i bersagli", "Golpear objetivos", "Acertar alvos", "Попади в цель", "Hedef Vur" },
	/* STR_DISTANCE */ { "Distance", "Distance", "Entfernung", "Distanza", "Distancia", "Distância", "Дистанция", "Mesafe" },

	/* STR_SHOOT_POWER_PREFIX */ { "Shoot Power : ", "Puissance de tir : ", "Schusskraft : ", "Potenza di tiro : ", "Potencia de tiro : ", "Potência de chute : ", "Сила удара : ", "Şut Gücü : " },
	/* STR_SWERVE_PREFIX */ { "Swerve : ", "Effet : ", "Effet : ", "Effetto : ", "Efecto : ", "Efeito : ", "Закрутка : ", "Efekt : " },
	/* STR_POKER_FACE_PREFIX */ { "Poker Face : ", "Poker Face : ", "Poker Face : ", "Poker Face : ", "Poker Face : ", "Poker Face : ", "Poker Face : ", "Poker Face : " },
	/* STR_SIZE_PREFIX */ { "Size : ", "Taille : ", "Größe : ", "Taglia : ", "Tamaño : ", "Tamanho : ", "Размер : ", "Boyut : " },
	/* STR_SPEED_PREFIX */ { "Speed : ", "Vitesse : ", "Geschwindigkeit : ", "Velocità : ", "Velocidad : ", "Velocidade : ", "Скорость : ", "Hız : " },
	/* STR_ANTICIPATION_PREFIX */ { "Anticipation : ", "Anticipation : ", "Antizipation : ", "Anticipazione : ", "Anticipación : ", "Antecipação : ", "Реакция : ", "Öngörü : " },
	/* STR_NOT_ENOUGH_GOLD */ { "You don't have enough gold for this upgrade.", "Vous n'avez pas assez d'or pour cette amélioration.", "Du hast nicht genug Gold für dieses Upgrade.", "Non hai abbastanza oro per questo potenziamento.", "No tienes suficiente oro para esta mejora.", "Você não tem ouro suficiente para esta melhoria.", "У вас недостаточно золота для этого улучшения.", "Bu yükseltme için yeterli altının yok." },
	/* STR_PURCHASE_GOLD_PROMPT */ { "Would you like to purchase some gold?", "Souhaitez-vous acheter de l'or ?", "Möchtest du etwas Gold kaufen?", "Vuoi acquistare dell'oro?", "¿Te gustaría comprar oro?", "Gostaria de comprar ouro?", "Хотите приобрести золото?", "Biraz altın satın almak ister misin?" },
	/* STR_SHIRT_TYPE */ { "Shirt Type", "Type de maillot", "Trikot-Typ", "Tipo di maglia", "Tipo de camiseta", "Tipo de camisa", "Тип футболки", "Forma Tipi" },
	/* STR_PRIMARY_COLOR */ { "Primary Color", "Couleur principale", "Primärfarbe", "Colore primario", "Color primario", "Cor primária", "Основной цвет", "Ana Renk" },
	/* STR_SECONDARY_COLOR */ { "Secondary Color", "Couleur secondaire", "Sekundärfarbe", "Colore secondario", "Color secundario", "Cor secundária", "Дополнительный цвет", "İkincil Renk" },
	/* STR_SHIRT_TEXT */ { "Shirt Text", "Texte du maillot", "Trikot-Text", "Testo maglia", "Texto de la camiseta", "Texto da camisa", "Текст на футболке", "Forma Yazısı" },
	/* STR_TEXT_COLOR */ { "Text Color", "Couleur du texte", "Textfarbe", "Colore del testo", "Color del texto", "Cor do texto", "Цвет текста", "Yazı Rengi" },
	/* STR_SHORT_TYPE */ { "Short Type", "Type de short", "Shorts-Typ", "Tipo di pantaloncini", "Tipo de pantalón", "Tipo de calção", "Тип шорт", "Şort Tipi" },
	/* STR_SOCKS_TYPE */ { "Socks Type", "Type de chaussettes", "Stutzen-Typ", "Tipo di calzettoni", "Tipo de medias", "Tipo de meias", "Тип гетр", "Çorap Tipi" },
	/* STR_HAIR_TYPE */ { "Hair Type", "Type de cheveux", "Frisur-Typ", "Tipo di capelli", "Tipo de cabello", "Tipo de cabelo", "Тип волос", "Saç Tipi" },
	/* STR_HAIR_COLOR */ { "Hair Color", "Couleur des cheveux", "Haarfarbe", "Colore dei capelli", "Color de cabello", "Cor do cabelo", "Цвет волос", "Saç Rengi" },
	/* STR_SKIN_TYPE */ { "Skin Type", "Type de peau", "Hauttyp", "Tipo di pelle", "Tipo de piel", "Tipo de pele", "Тип кожи", "Ten Tipi" },
	/* STR_TEAM */ { "Team", "Équipe", "Team", "Squadra", "Equipo", "Time", "Команда", "Takım" },
	/* STR_OFFENSIVE_SKILLS */ { "Offensive Skills", "Compétences offensives", "Offensive Fähigkeiten", "Abilità offensive", "Habilidades ofensivas", "Habilidades ofensivas", "Атакующие навыки", "Hücum Yetenekleri" },
	/* STR_DEFENSIVE_SKILLS */ { "Defensive Skills", "Compétences défensives", "Defensive Fähigkeiten", "Abilità difensive", "Habilidades defensivas", "Habilidades defensivas", "Защитные навыки", "Savunma Yetenekleri" },
	/* STR_SHOES */ { "Shoes", "Chaussures", "Schuhe", "Scarpe", "Zapatos", "Chuteiras", "Бутсы", "Ayakkabılar" },
	/* STR_BALL_TYPE */ { "Ball Type", "Type de ballon", "Ball-Typ", "Tipo di pallone", "Tipo de balón", "Tipo de bola", "Тип мяча", "Top Tipi" },
	/* STR_BONUS_NONE */ { "No Bonus", "Aucun bonus", "Kein Bonus", "Nessun bonus", "Sin bonificación", "Sem bônus", "Без бонуса", "Bonus Yok" },
	/* STR_BONUS_PLUS1_POWER */ { "+1 Power", "+1 Puissance", "+1 Kraft", "+1 Potenza", "+1 Potencia", "+1 Potência", "+1 Сила", "+1 Güç" },
	/* STR_BONUS_PLUS1_SWERVE */ { "+1 Swerve", "+1 Effet", "+1 Effet", "+1 Effetto", "+1 Efecto", "+1 Efeito", "+1 Закрутка", "+1 Efekt" },
	/* STR_BONUS_PLUS1_POWER_SWERVE */ { "+1 Power,+1 Swerve", "+1 Puissance, +1 Effet", "+1 Kraft, +1 Effet", "+1 Potenza, +1 Effetto", "+1 Potencia, +1 Efecto", "+1 Potência, +1 Efeito", "+1 Сила, +1 Закрутка", "+1 Güç, +1 Efekt" },
	/* STR_BONUS_PLUS2_POWER_SWERVE */ { "+2 Power,+2 Swerve", "+2 Puissance, +2 Effet", "+2 Kraft, +2 Effet", "+2 Potenza, +2 Effetto", "+2 Potencia, +2 Efecto", "+2 Potência, +2 Efeito", "+2 Сила, +2 Закрутка", "+2 Güç, +2 Efekt" },
	/* STR_BONUS_PLUS1_POKERFACE */ { "+1 Poker Face", "+1 Poker Face", "+1 Poker Face", "+1 Poker Face", "+1 Poker Face", "+1 Poker Face", "+1 Poker Face", "+1 Poker Face" },
	/* STR_BONUS_PLUS2_POKERFACE */ { "+2 Poker Face", "+2 Poker Face", "+2 Poker Face", "+2 Poker Face", "+2 Poker Face", "+2 Poker Face", "+2 Poker Face", "+2 Poker Face" },

	/* STR_WORLD_BEST_GOALS */ { "WORLD BEST GOALS", "MEILLEURS BUTS MONDIAUX", "WELTBESTE TORE", "MIGLIORI GOL DEL MONDO", "MEJORES GOLES DEL MUNDO", "MELHORES GOLS DO MUNDO", "ЛУЧШИЕ ГОЛЫ МИРА", "DÜNYANIN EN İYİ GOLLERİ" },
	/* STR_TODAYS_BEST_GOALS */ { "TODAY'S BEST GOALS", "MEILLEURS BUTS DU JOUR", "HEUTE BESTE TORE", "MIGLIORI GOL DI OGGI", "MEJORES GOLES DE HOY", "MELHORES GOLS DE HOJE", "ЛУЧШИЕ ГОЛЫ СЕГОДНЯ", "BUGÜNÜN EN İYİ GOLLERİ" },
	/* STR_YOUR_BEST_GOALS */ { "YOUR BEST GOALS", "VOS MEILLEURS BUTS", "DEINE BESTEN TORE", "I TUOI MIGLIORI GOL", "TUS MEJORES GOLES", "SEUS MELHORES GOLS", "ВАШИ ЛУЧШИЕ ГОЛЫ", "EN İYİ GOLLERİN" },

	/* STR_RESTORE_NO_ADS */ { "Restore No-Ads", "Restaurer Sans Pub", "Werbefrei wiederherstellen", "Ripristina No-Pubblicità", "Restaurar Sin Anuncios", "Restaurar Sem Anúncios", "Восстановить покупку", "Reklamsızı Geri Yükle" },
	/* STR_MARKET */ { "Market", "Boutique", "Shop", "Negozio", "Tienda", "Loja", "Магазин", "Market" },
	/* STR_STORE_NOTE */ { "Note : Any of the purchases will remove advertisements!", "Remarque : tout achat supprimera les publicités !", "Hinweis: Jeder Kauf entfernt die Werbung!", "Nota: qualsiasi acquisto rimuoverà le pubblicità!", "Nota: cualquier compra eliminará los anuncios!", "Nota: qualquer compra removerá os anúncios!", "Примечание: любая покупка уберёт рекламу!", "Not: Yapılacak herhangi bir satın alma reklamları kaldıracaktır!" },

	/* STR_SEARCH_TIME_PREFIX */ { "Search Time : ", "Temps de recherche : ", "Suchzeit : ", "Tempo di ricerca : ", "Tiempo de búsqueda : ", "Tempo de busca : ", "Время поиска : ", "Arama Süresi : " },

	/* STR_SCORE_PREFIX */ { "Score : ", "Score : ", "Punktzahl : ", "Punteggio : ", "Puntuación : ", "Pontuação : ", "Счёт : ", "Skor : " },
	/* STR_SKIP_TUTORIAL */ { "Skip Tutorial", "Passer le tutoriel", "Tutorial überspringen", "Salta tutorial", "Omitir tutorial", "Pular tutorial", "Пропустить обучение", "Eğitimi Atla" },
	/* STR_CONNECTION_LOST */ { "Connection lost with opponent.", "Connexion perdue avec l'adversaire.", "Verbindung zum Gegner verloren.", "Connessione persa con l'avversario.", "Se perdió la conexión con el oponente.", "Conexão perdida com o oponente.", "Соединение с соперником потеряно.", "Rakiple bağlantı kesildi." },
	/* STR_PAUSED */ { "Paused", "En pause", "Pausiert", "In pausa", "Pausado", "Pausado", "Пауза", "Duraklatıldı" },
	/* STR_RESUME */ { "Resume", "Reprendre", "Fortsetzen", "Riprendi", "Reanudar", "Continuar", "Продолжить", "Devam Et" },
	/* STR_QUIT */ { "Quit", "Quitter", "Beenden", "Esci", "Salir", "Sair", "Выход", "Çıkış" },
	/* STR_OTHER_PLAYERS_TURN */ { "Other Player's Turn", "Tour de l'adversaire", "Zug des Gegners", "Turno dell'avversario", "Turno del oponente", "Vez do oponente", "Ход соперника", "Rakibin Sırası" },
	/* STR_TUTORIAL_WELCOME */ { "Welcome to Digital Soccer.\nTo skip tutorial you can\ntap 'Skip Tutorial' button.", "Bienvenue dans Digital Soccer.\nPour passer le tutoriel,\nappuyez sur 'Passer le tutoriel'.", "Willkommen bei Digital Soccer.\nUm das Tutorial zu überspringen,\ntippe auf 'Tutorial überspringen'.", "Benvenuto in Digital Soccer.\nPer saltare il tutorial,\ntocca 'Salta tutorial'.", "Bienvenido a Digital Soccer.\nPara omitir el tutorial,\ntoca 'Omitir tutorial'.", "Bem-vindo ao Digital Soccer.\nPara pular o tutorial,\ntoque em 'Pular tutorial'.", "Добро пожаловать в Digital Soccer.\nЧтобы пропустить обучение,\nнажмите «Пропустить обучение».", "Digital Soccer'a hoş geldin.\nEğitimi atlamak için\n'Eğitimi Atla' düğmesine dokun." },
	/* STR_GOALKEEPER_UPGRADED */ { "Goalkeeper Upgraded!", "Gardien amélioré !", "Torwart verbessert!", "Portiere potenziato!", "¡Portero mejorado!", "Goleiro aprimorado!", "Вратарь улучшен!", "Kaleci Geliştirildi!" },
	/* STR_BALL_LEFT_PREFIX */ { "Ball Left :", "Balles restantes :", "Bälle übrig :", "Palloni rimasti :", "Balones restantes :", "Bolas restantes :", "Осталось мячей :", "Kalan Top :" },

	/* STR_TUTORIAL_TURN */ { "Hold down turn left button\nuntil shooting direction\nshows the left crossbar.", "Maintenez le bouton tourner à gauche\njusqu'à ce que la direction de tir\nvise le poteau gauche.", "Halte die Linksdreh-Taste gedrückt,\nbis die Schussrichtung\nauf die linke Torlatte zeigt.", "Tieni premuto il pulsante gira a sinistra\nfinché la direzione di tiro\nnon punta alla traversa sinistra.", "Mantén pulsado el botón de girar a la izquierda\nhasta que la dirección de tiro\napunte al poste izquierdo.", "Segure o botão de virar à esquerda\naté que a direção do chute\naponte para a trave esquerda.", "Удерживайте кнопку поворота влево,\nпока направление удара\nне укажет на левую штангу.", "Sola dönüş düğmesini basılı tut,\nşut yönü sol direği\ngösterene kadar." },
	/* STR_TUTORIAL_AIM */ { "Now drag your finger on\nthe red area to move kick\npoint on blinking target.", "Faites glisser votre doigt sur\nla zone rouge pour déplacer le point\nde frappe sur la cible clignotante.", "Ziehe nun deinen Finger über\nden roten Bereich, um den Schusspunkt\nauf das blinkende Ziel zu bewegen.", "Ora trascina il dito sulla\nzona rossa per spostare il punto\ndi tiro sul bersaglio lampeggiante.", "Ahora arrastra tu dedo sobre\nel área roja para mover el punto\nde tiro hacia el objetivo parpadeante.", "Agora arraste seu dedo sobre\na área vermelha para mover o ponto\nde chute até o alvo piscando.", "Теперь проведите пальцем по\nкрасной зоне, чтобы навести точку\nудара на мигающую цель.", "Şimdi parmağını kırmızı alan\nüzerinde sürükleyerek yanıp sönen\nhedefe şut noktasını taşı." },
	/* STR_TUTORIAL_POWER */ { "Now drag your finger on\nthe power bar to adjust\nyour shoot power.", "Faites glisser votre doigt sur\nla barre de puissance pour ajuster\nla puissance de votre tir.", "Ziehe nun deinen Finger über\nden Kraftbalken, um deine\nSchusskraft anzupassen.", "Ora trascina il dito sulla\nbarra della potenza per regolare\nla potenza del tuo tiro.", "Ahora arrastra tu dedo sobre\nla barra de potencia para ajustar\nla potencia de tu tiro.", "Agora arraste seu dedo sobre\na barra de potência para ajustar\na potência do seu chute.", "Теперь проведите пальцем по\nшкале силы, чтобы настроить\nсилу своего удара.", "Şimdi parmağını güç çubuğu\nüzerinde sürükleyerek şut gücünü\nayarla." },
	/* STR_TUTORIAL_CONFIRM */ { "Now it is time to confirm\nyour shoot. Press kick\nbutton to complete tutorial.", "Il est maintenant temps de confirmer\nvotre tir. Appuyez sur le bouton\nde tir pour terminer le tutoriel.", "Jetzt ist es Zeit, deinen Schuss\nzu bestätigen. Drücke die Schuss-Taste,\num das Tutorial abzuschließen.", "Ora è il momento di confermare\nil tuo tiro. Premi il pulsante\ndi tiro per completare il tutorial.", "Ahora es el momento de confirmar\ntu tiro. Presiona el botón\nde disparo para completar el tutorial.", "Agora é hora de confirmar\nseu chute. Pressione o botão\nde chute para concluir o tutorial.", "Теперь пора подтвердить\nваш удар. Нажмите кнопку удара,\nчтобы завершить обучение.", "Şimdi şutunu onaylama\nzamanı. Eğitimi tamamlamak için\nşut düğmesine bas." },

	/* STR_VS */ { "VS", "VS", "VS", "VS", "VS", "VS", "VS", "VS" },
	/* STR_SUCCEED */ { "Succeed", "Réussi", "Erfolg", "Riuscito", "Logrado", "Sucesso", "Успех", "Başarılı" },
	/* STR_FAILED */ { "Failed", "Échoué", "Fehlgeschlagen", "Fallito", "Fallido", "Falhou", "Неудача", "Başarısız" },
	/* STR_YOU_WIN */ { "You Win", "Vous gagnez", "Du gewinnst", "Hai vinto", "Ganaste", "Você venceu", "Вы выиграли", "Kazandın" },
	/* STR_DRAW */ { "Draw", "Match nul", "Unentschieden", "Pareggio", "Empate", "Empate", "Ничья", "Berabere" },
	/* STR_YOU_LOSE */ { "You Lose", "Vous perdez", "Du verlierst", "Hai perso", "Perdiste", "Você perdeu", "Вы проиграли", "Kaybettin" },
	/* STR_CONTINUE */ { "Continue", "Continuer", "Weiter", "Continua", "Continuar", "Continuar", "Продолжить", "Devam Et" },
	/* STR_LOADING */ { "loading...", "chargement...", "lädt...", "caricamento...", "cargando...", "carregando...", "загрузка...", "yükleniyor..." },
	/* STR_SHOOT_POWER */ { "Shoot Power", "Puissance de tir", "Schusskraft", "Potenza di tiro", "Potencia de tiro", "Potência de chute", "Сила удара", "Şut Gücü" },
	/* STR_SWERVE */ { "Swerve", "Effet", "Effet", "Effetto", "Efecto", "Efeito", "Закрутка", "Efekt" },
	/* STR_POKER_FACE */ { "Poker Face", "Poker Face", "Poker Face", "Poker Face", "Poker Face", "Poker Face", "Poker Face", "Poker Face" },
	/* STR_SIZE */ { "Size", "Taille", "Größe", "Taglia", "Tamaño", "Tamanho", "Размер", "Boyut" },
	/* STR_SPEED */ { "Speed", "Vitesse", "Geschwindigkeit", "Velocità", "Velocidad", "Velocidade", "Скорость", "Hız" },
	/* STR_ANTICIPATION */ { "Anticipation", "Anticipation", "Antizipation", "Anticipazione", "Anticipación", "Antecipação", "Реакция", "Öngörü" },
};

const char* L(StringId id)
{
	return kStringTable[id][getLanguage()];
}

std::vector<std::string> L_lines(StringId id)
{
	std::vector<std::string> result;
	std::string text = kStringTable[id][getLanguage()];

	size_t start = 0;
	size_t pos;
	while ((pos = text.find('\n', start)) != std::string::npos)
	{
		result.push_back(text.substr(start, pos - start));
		start = pos + 1;
	}
	result.push_back(text.substr(start));

	return result;
}

static const char* const kPlayerTurnFormat[LANG_COUNT] = {
	"%s's Turn", "Tour de %s", "%s ist am Zug", "Turno di %s", "Turno de %s", "Vez de %s", "Ход: %s", "Sıra: %s"
};

std::string formatPlayerTurn(const std::string& playerName)
{
	char buffer[256];
	snprintf(buffer, sizeof(buffer), kPlayerTurnFormat[getLanguage()], playerName.c_str());
	return std::string(buffer);
}

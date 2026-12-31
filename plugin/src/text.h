/* Languages of the CIC that the app speaks. Spanish is the text of the code itself, the key of the table below. */
enum {N57_ENGLISH,N57_SPANISH,N57_FRENCH,N57_GERMAN,N57_ITALIAN,N57_DUTCH,N57_PORTUGUESE,N57_POLISH};
/* UTF-8. The fonts of LVGL have ASCII only: ui.c takes the accents off for them. */
/* Display only. Preserve wire values, numeric fields, units and unknown PRG text. */
#include <string.h>
/* to: English, French, German, Italian, Dutch, Portuguese, Polish. A longer text goes before one that it begins with. */
static const struct {const char *es,*to[7];} translations[]={
    {"Volver a las pantallas de serie",{"Back to the standard screens","Revenir aux écrans d'origine","Zurück zu den Standardseiten","Torna alle schermate standard","Terug naar de standaardschermen","Voltar aos ecrãs de origem","Wróć do ekranów standardowych"}},
    {"Centralita secundaria (13)",{"Secondary ECU (13)","ECU secondaire (13)","Zweites Steuergerät (13)","Centralina secondaria (13)","Tweede regeleenheid (13)","Centralina secundária (13)","Sterownik dodatkowy (13)"}},
    {"Centralita principal (12)",{"Primary ECU (12)","ECU principal (12)","Hauptsteuergerät (12)","Centralina principale (12)","Hoofdregeleenheid (12)","Centralina principal (12)","Sterownik główny (12)"}},
    {"Idioma: automatico",{"Language: automatic","Langue: automatique","Sprache: automatisch","Lingua: automatica","Taal: automatisch","Idioma: automático","Język: automatycznie"}},
    {"Automatico: idioma del CIC",{"Automatic: CIC language","Automatique: langue du CIC","Automatisch: Sprache des CIC","Automatico: lingua del CIC","Automatisch: taal van de CIC","Automático: idioma do CIC","Automatycznie: język CIC"}},
    {"Idioma",{"Language","Langue","Sprache","Lingua","Taal","Idioma","Język"}},
#ifdef N57_BMW_LIST_TEXT /* menu entry and BMW lists */
    {"Este motor no da estos valores",{"This engine does not provide these values","Ce moteur ne fournit pas ces valeurs","Dieser Motor liefert diese Werte nicht","Questo motore non fornisce questi valori","Deze motor geeft deze waarden niet","Este motor não fornece estes valores","Ten silnik nie podaje tych wartości"}},
    {"No se pudo iniciar el servicio",{"Could not start service","Impossible de démarrer le service","Dienst konnte nicht gestartet werden","Impossibile avviare il servizio","Kan de dienst niet starten","Não foi possível iniciar o serviço","Nie można uruchomić usługi"}},
    {"Segunda centralita de motor",{"Second engine ECU","Second calculateur moteur","Zweites Motorsteuergerät","Seconda centralina motore","Tweede motorregeleenheid","Segunda centralina do motor","Drugi sterownik silnika"}},
    {"Iniciar CIC Studio",{"Start CIC Studio","Lancer CIC Studio","CIC Studio starten","Avvia CIC Studio","CIC Studio starten","Iniciar o CIC Studio","Uruchom CIC Studio"}},
    {"Registro CSV",{"CSV log","Journal CSV","CSV-Aufzeichnung","Registro CSV","CSV-registratie","Registo CSV","Zapis CSV"}},
    {"Inactiva",{"Inactive","Inactive","Inaktiv","Inattiva","Inactief","Inativa","Nieaktywna"}},
    {"Averias",{"Fault codes","Défauts","Fehler","Guasti","Storingen","Avarias","Usterki"}},
    {"Volver",{"Back","Retour","Zurück","Indietro","Terug","Voltar","Wstecz"}},
    {"AVISO",{"WARNING","ALERTE","WARNUNG","AVVISO","WAARSCHUWING","AVISO","OSTRZEŻENIE"}},
#endif
    {"DPF",{"DPF","FAP","DPF","DPF","DPF","DPF","DPF"}},
    {"mg/ciclo",{"mg/cycle","mg/cycle","mg/Hub","mg/ciclo","mg/cyclus","mg/ciclo","mg/cykl"}},
    {"Arriba/abajo: indicador   Der: asignar favorito   Izq: cambiar hueco",{"Up/down: gauge   Right: set favorite   Left: change slot","Haut/bas: indicateur   Droite: favori   Gauche: changer de place","Hoch/runter: Anzeige   Rechts: Favorit   Links: Platz wechseln","Su/giù: indicatore   Destra: preferito   Sinistra: cambia posto","Omhoog/omlaag: meter   Rechts: favoriet   Links: plaats wisselen","Cima/baixo: indicador   Direita: favorito   Esquerda: mudar lugar","Góra/dół: wskaźnik   Prawo: ulubiony   Lewo: zmień miejsce"}},
    {"Falta perfil ECU verificado / no se consulta el motor",{"No verified ECU profile / engine not queried","Aucun profil ECU vérifié / moteur non interrogé","Kein geprüftes ECU-Profil / Motor wird nicht abgefragt","Nessun profilo ECU verificato / motore non interrogato","Geen gecontroleerd ECU-profiel / motor niet uitgelezen","Sem perfil ECU verificado / motor não consultado","Brak sprawdzonego profilu ECU / silnik nieodpytywany"}},
    {"Trabajo ECU rechazado / reintentando identificacion",{"ECU job rejected / retrying identification","Lecture refusée par l'ECU / nouvelle identification","ECU-Abfrage abgelehnt / neue Identifikation","Lettura rifiutata dalla ECU / nuova identificazione","ECU-opdracht geweigerd / opnieuw identificeren","Leitura recusada pela ECU / nova identificação","ECU odrzuciło odczyt / ponowna identyfikacja"}},
    {"Escala normalizada 0-100%  /  ventana de 5 minutos",{"Normalized scale 0-100%  /  5-minute window","Échelle normalisée 0-100%  /  fenêtre de 5 minutes","Normierte Skala 0-100%  /  Fenster von 5 Minuten","Scala normalizzata 0-100%  /  finestra di 5 minuti","Genormaliseerde schaal 0-100%  /  venster van 5 minuten","Escala normalizada 0-100%  /  janela de 5 minutos","Skala znormalizowana 0-100%  /  okno 5 minut"}},
    {"Conexion ECU perdida / reintentando identificacion",{"ECU disconnected / retrying identification","Liaison ECU perdue / nouvelle identification","ECU-Verbindung verloren / neue Identifikation","Connessione ECU persa / nuova identificazione","ECU-verbinding verbroken / opnieuw identificeren","Ligação à ECU perdida / nova identificação","Utracono połączenie z ECU / ponowna identyfikacja"}},
    {"Registro detenido: almacenamiento no disponible",{"Logging stopped: storage unavailable","Journal arrêté: stockage indisponible","Aufzeichnung gestoppt: Speicher nicht verfügbar","Registro interrotto: memoria non disponibile","Registratie gestopt: opslag niet beschikbaar","Registo parado: armazenamento indisponível","Zapis zatrzymany: pamięć niedostępna"}},
    {"Sin respuesta de la ECU / poner contacto",{"No reply from the ECU / switch the ignition on","Pas de réponse de l'ECU / mettre le contact","Keine Antwort der ECU / Zündung einschalten","Nessuna risposta dalla ECU / inserire il contatto","Geen antwoord van de ECU / contact aanzetten","Sem resposta da ECU / ligar a ignição","Brak odpowiedzi ECU / włącz zapłon"}},
    {"Servicio de diagnosis no disponible",{"Diagnosis service unavailable","Service de diagnostic indisponible","Diagnosedienst nicht verfügbar","Servizio di diagnosi non disponibile","Diagnosedienst niet beschikbaar","Serviço de diagnóstico indisponível","Usługa diagnostyczna niedostępna"}},
    {"Identificando ECU",{"Identifying ECU","Identification de l'ECU","ECU wird identifiziert","Identificazione ECU","ECU identificeren","A identificar a ECU","Identyfikacja ECU"}},
    {"ECU identificada / valores de solo lectura",{"ECU identified / read-only data","ECU identifiée / lecture seule","ECU identifiziert / nur Lesezugriff","ECU identificata / sola lettura","ECU geïdentificeerd / alleen lezen","ECU identificada / só leitura","ECU zidentyfikowane / tylko odczyt"}},
    {"Operacion anterior pendiente de confirmar",{"Previous operation pending","Opération précédente en attente","Vorheriger Vorgang läuft noch","Operazione precedente in attesa","Vorige bewerking nog bezig","Operação anterior pendente","Poprzednia operacja w toku"}},
    {"Registro desactivado: error de escritura",{"Logging disabled: write error","Journal désactivé: erreur d'écriture","Aufzeichnung aus: Schreibfehler","Registro disattivato: errore di scrittura","Registratie uit: schrijffout","Registo desativado: erro de escrita","Zapis wyłączony: błąd zapisu"}},
    {"ECU sin perfil de lectura compatible",{"No compatible ECU read profile","Aucun profil de lecture compatible","Kein passendes Leseprofil für die ECU","Nessun profilo di lettura compatibile","Geen passend leesprofiel voor de ECU","Sem perfil de leitura compatível","Brak zgodnego profilu odczytu ECU"}},
    {"Registros exportados a USB / CFW_DATA",{"Logs exported to USB / CFW_DATA","Journaux exportés vers USB / CFW_DATA","Aufzeichnungen auf USB exportiert / CFW_DATA","Registri esportati su USB / CFW_DATA","Logs geëxporteerd naar USB / CFW_DATA","Registos exportados para USB / CFW_DATA","Zapisy wyeksportowane na USB / CFW_DATA"}},
    {"No se pudieron exportar registros",{"Could not export logs","Impossible d'exporter les journaux","Export der Aufzeichnungen fehlgeschlagen","Impossibile esportare i registri","Kan de logs niet exporteren","Não foi possível exportar os registos","Nie można wyeksportować zapisów"}},
#ifndef N57_PRODUCTION
    {"DEMO - sin conexion al vehiculo",{"DEMO - vehicle offline","DEMO - véhicule non connecté","DEMO - Fahrzeug nicht verbunden","DEMO - veicolo non collegato","DEMO - voertuig niet verbonden","DEMO - veículo não ligado","DEMO - brak połączenia z pojazdem"}},
#endif
    {"No se pudieron guardar ajustes",{"Could not save settings","Impossible d'enregistrer les réglages","Einstellungen konnten nicht gespeichert werden","Impossibile salvare le impostazioni","Kan de instellingen niet opslaan","Não foi possível guardar as definições","Nie można zapisać ustawień"}},
    {"Sin identificacion verificada",{"Identity not verified","Identité non vérifiée","Identität nicht geprüft","Identità non verificata","Identiteit niet gecontroleerd","Identidade não verificada","Tożsamość niesprawdzona"}},
    {"AVISO PERSONAL / refrigerante",{"CUSTOM WARNING / coolant","ALERTE PERSONNELLE / eau","EIGENE WARNUNG / Kühlmittel","AVVISO PERSONALE / acqua","EIGEN WAARSCHUWING / koelvloeistof","AVISO PESSOAL / água","WŁASNE OSTRZEŻENIE / płyn chłodzący"}},
    {"Reiniciar maximos de sesion",{"Reset session peaks","Effacer les maximums de session","Höchstwerte der Sitzung löschen","Azzera i massimi della sessione","Maxima van de sessie wissen","Repor os máximos da sessão","Wyzeruj maksima sesji"}},
    {"Aviso personal refrigerante",{"Coolant warning","Alerte eau","Kühlmittelwarnung","Avviso acqua","Waarschuwing koelvloeistof","Aviso água","Ostrzeżenie: płyn chłodzący"}},
    {"Falta perfil ECU verificado",{"No verified ECU profile","Aucun profil ECU vérifié","Kein geprüftes ECU-Profil","Nessun profilo ECU verificato","Geen gecontroleerd ECU-profiel","Sem perfil ECU verificado","Brak sprawdzonego profilu ECU"}},
#ifndef N57_PRODUCTION
    {"N57 3.0 / datos simulados",{"N57 3.0 / simulated data","N57 3.0 / données simulées","N57 3.0 / simulierte Daten","N57 3.0 / dati simulati","N57 3.0 / gesimuleerde gegevens","N57 3.0 / dados simulados","N57 3.0 / dane symulowane"}},
#endif
    {"Registro CSV: desactivado",{"CSV logging: off","Journal CSV: désactivé","CSV-Aufzeichnung: aus","Registro CSV: disattivato","CSV-registratie: uit","Registo CSV: desativado","Zapis CSV: wyłączony"}},
    {"Exportar registros a USB",{"Export logs to USB","Exporter les journaux vers USB","Aufzeichnungen auf USB exportieren","Esporta i registri su USB","Logs naar USB exporteren","Exportar registos para USB","Eksportuj zapisy na USB"}},
    {"Importar pantallas del USB",{"Import screens from USB","Importer les écrans depuis l'USB","Seiten von USB importieren","Importa schermate da USB","Schermen van USB importeren","Importar ecrãs do USB","Importuj ekrany z USB"}},
    {"no hay CFW_DATA/cic-studio-s2/screens.txt",{"no CFW_DATA/cic-studio-s2/screens.txt","pas de CFW_DATA/cic-studio-s2/screens.txt","CFW_DATA/cic-studio-s2/screens.txt fehlt","manca CFW_DATA/cic-studio-s2/screens.txt","geen CFW_DATA/cic-studio-s2/screens.txt","falta CFW_DATA/cic-studio-s2/screens.txt","brak CFW_DATA/cic-studio-s2/screens.txt"}},
    {"no es un fichero de pantallas",{"not a screens file","pas un fichier d'écrans","keine Seitendatei","non è un file di schermate","geen schermbestand","não é um ficheiro de ecrãs","to nie jest plik ekranów"}},
    {"pantallas importadas",{"screens imported","écrans importés","Bildschirme importiert","schermi importati","schermen geïmporteerd","ecrãs importados","ekrany zaimportowane"}},
    {"pantalla por defecto importada",{"default screen imported","écran par défaut importé","Standardbildschirm importiert","schermo predefinito importato","standaardscherm geïmporteerd","ecrã predefinido importado","ekran domyślny zaimportowany"}},
    {"pantalla 1 importada",{"screen 1 imported","écran 1 importé","Bildschirm 1 importiert","schermo 1 importato","scherm 1 geïmporteerd","ecrã 1 importado","ekran 1 zaimportowany"}},
    {"pantalla 2 importada",{"screen 2 imported","écran 2 importé","Bildschirm 2 importiert","schermo 2 importato","scherm 2 geïmporteerd","ecrã 2 importado","ekran 2 zaimportowany"}},
    {"pantallas de serie",{"standard screens","écrans d'origine","Standardseiten","schermate standard","standaardschermen","ecrãs de origem","ekrany standardowe"}},
    {"Configuracion: Por defecto",{"Screens: Default","Configuration: Par défaut","Seiten: Standard","Schermate: Predefinita","Schermen: Standaard","Ecrãs: Predefinido","Ekrany: Domyślny"}},
    {"Configuracion: Pantalla",{"Screens: Screen","Configuration: Écran","Seiten: Bildschirm","Schermate: Schermo","Schermen: Scherm","Ecrãs: Ecrã","Ekrany: Ekran"}},
    {"no se pudo guardar",{"could not save","enregistrement impossible","Speichern fehlgeschlagen","impossibile salvare","opslaan mislukt","não foi possível guardar","nie można zapisać"}},
    {"fichero demasiado grande",{"file too large","fichier trop grand","Datei zu groß","file troppo grande","bestand te groot","ficheiro demasiado grande","plik zbyt duży"}},
    {"palabra desconocida",{"unknown word","mot inconnu","unbekanntes Wort","parola sconosciuta","onbekend woord","palavra desconhecida","nieznane słowo"}},
    {"valor desconocido",{"unknown value","valeur inconnue","unbekannter Wert","valore sconosciuto","onbekende waarde","valor desconhecido","nieznana wartość"}},
    {"numero incorrecto",{"wrong number","nombre incorrect","falsche Zahl","numero errato","onjuist getal","número incorreto","błędna liczba"}},
    {"fuera de la pantalla",{"outside the screen","hors de l'écran","außerhalb des Bildschirms","fuori dallo schermo","buiten het scherm","fora do ecrã","poza ekranem"}},
    {"encima de otro elemento",{"on top of another item","superposé à un autre élément","über einem anderen Element","sopra un altro elemento","over een ander element","sobre outro elemento","na innym elemencie"}},
    {"escala incorrecta",{"wrong scale","échelle incorrecte","falsche Skala","scala errata","onjuiste schaal","escala incorreta","błędna skala"}},
    {"demasiados elementos",{"too many items","trop d'éléments","zu viele Elemente","troppi elementi","te veel elementen","demasiados elementos","za dużo elementów"}},
    {"titulo incorrecto",{"wrong title","titre incorrect","falscher Titel","titolo errato","onjuiste titel","título incorreto","błędny tytuł"}},
    {"falta contenido",{"something is missing","contenu manquant","Inhalt fehlt","contenuto mancante","inhoud ontbreekt","falta conteúdo","brak zawartości"}},
    {"linea fuera de lugar",{"line in the wrong place","ligne mal placée","Zeile an falscher Stelle","riga fuori posto","regel op de verkeerde plaats","linha fora do lugar","wiersz w złym miejscu"}},
    {"linea",{"line","ligne","Zeile","riga","regel","linha","wiersz"}},
    {"AVISO PERSONAL / aceite",{"CUSTOM WARNING / oil","ALERTE PERSONNELLE / huile","EIGENE WARNUNG / Öl","AVVISO PERSONALE / olio","EIGEN WAARSCHUWING / olie","AVISO PESSOAL / óleo","WŁASNE OSTRZEŻENIE / olej"}},
    {"Registro CSV: activado",{"CSV logging: on","Journal CSV: activé","CSV-Aufzeichnung: ein","Registro CSV: attivato","CSV-registratie: aan","Registo CSV: ativado","Zapis CSV: włączony"}},
    {"AVISO PERSONAL / turbo",{"CUSTOM WARNING / boost","ALERTE PERSONNELLE / turbo","EIGENE WARNUNG / Ladedruck","AVVISO PERSONALE / turbo","EIGEN WAARSCHUWING / turbo","AVISO PESSOAL / turbo","WŁASNE OSTRZEŻENIE / turbo"}},
    {"Aviso personal aceite",{"Oil warning","Alerte huile","Ölwarnung","Avviso olio","Waarschuwing olie","Aviso óleo","Ostrzeżenie: olej"}},
    {"Sin maximo registrado",{"No peak recorded","Aucun maximum enregistré","Kein Höchstwert erfasst","Nessun massimo registrato","Geen maximum geregistreerd","Nenhum máximo registado","Brak zapisanego maksimum"}},
    {"Aviso personal turbo",{"Boost warning","Alerte turbo","Ladedruckwarnung","Avviso turbo","Waarschuwing turbo","Aviso turbo","Ostrzeżenie: turbo"}},
    {"Turbo objetivo abs.",{"Target boost (abs.)","Turbo cible abs.","Ladedruck Soll abs.","Turbo obiettivo ass.","Doelturbodruk abs.","Turbo alvo abs.","Doład. zadane abs."}},
    {"ECU sin identificar",{"ECU not identified","ECU non identifiée","ECU nicht identifiziert","ECU non identificata","ECU niet geïdentificeerd","ECU não identificada","ECU niezidentyfikowane"}},
    {"Desde regeneracion",{"Since regeneration","Depuis régénération","Seit Regeneration","Dalla rigenerazione","Sinds regeneratie","Desde regeneração","Od regeneracji"}},
    {"Admision absoluta",{"Intake pressure (abs.)","Admission absolue","Ansaugdruck abs.","Aspirazione assoluta","Inlaatdruk absoluut","Admissão absoluta","Ciśnienie dolotu abs."}},
    {"Potencia estimada",{"Estimated power","Puissance estimée","Geschätzte Leistung","Potenza stimata","Geschat vermogen","Potência estimada","Moc szacowana"}},
    {"Maximo de sesion",{"Session peak","Maximum de session","Höchstwert der Sitzung","Massimo della sessione","Maximum van de sessie","Máximo da sessão","Maksimum sesji"}},
    {"Diferencial DPF filtrado",{"DPF pressure drop filtered","Différentiel FAP filtré","DPF-Differenzdruck gefiltert","Differenziale DPF filtrato","DPF-drukverschil gefilterd","Diferencial DPF filtrado","Różnica ciśnień DPF filtrowana"}},
    {"Diferencial DPF sin corregir",{"DPF pressure drop uncorrected","Différentiel FAP non corrigé","DPF-Differenzdruck unkorrigiert","Differenziale DPF non corretto","DPF-drukverschil ongecorrigeerd","Diferencial DPF sem correção","Różnica ciśnień DPF bez korekty"}},
    {"Diferencial DPF",{"DPF pressure drop","Différentiel FAP","DPF-Differenzdruck","Differenziale DPF","DPF-drukverschil","Diferencial DPF","Różnica ciśnień DPF"}},
    {"Turbo relativo",{"Boost (gauge)","Turbo relatif","Ladedruck relativ","Turbo relativo","Turbodruk relatief","Turbo relativo","Doładowanie względne"}},
    {"Rail objetivo",{"Target rail pressure","Rail cible","Raildruck Soll","Rail obiettivo","Doelraildruk","Rail alvo","Rail zadane"}},
    {"Refrigerante",{"Coolant","Eau","Kühlmittel","Acqua","Koelvloeistof","Água","Płyn chłodzący"}},
    {"Potencia: CV",{"Power: PS","Puissance: CV","Leistung: PS","Potenza: CV","Vermogen: pk","Potência: cv","Moc: KM"}},
    {"Potencia: kW",{"Power: kW","Puissance: kW","Leistung: kW","Potenza: kW","Vermogen: kW","Potência: kW","Moc: kW"}},
    {"Atmosferica",{"Atmospheric pressure","Atmosphérique","Luftdruck","Atmosferica","Luchtdruk","Atmosférica","Atmosferyczne"}},
    {"Caudal aire",{"Air flow","Débit d'air","Luftmasse","Portata aria","Luchtstroom","Caudal de ar","Przepływ powietrza"}},
    {"Entrada DPF",{"DPF inlet","Entrée FAP","DPF-Eingang","Ingresso DPF","DPF-inlaat","Entrada DPF","Wlot DPF"}},
    {"Regenerando",{"Regeneration","Régénération","Regeneration","Rigenerazione","Regeneratie","Regeneração","Regeneracja"}},
    {"TURBO / BAR",{"BOOST / BAR","TURBO / BAR","LADEDRUCK / BAR","TURBO / BAR","TURBO / BAR","TURBO / BAR","TURBO / BAR"}},
    {"desactivado",{"off","désactivée","aus","disattivato","uit","desativado","wyłączone"}},
    {"Conduccion",{"Driving","Conduite","Fahren","Guida","Rijden","Condução","Jazda"}},
    {"Acelerador",{"Accelerator","Accélérateur","Fahrpedal","Acceleratore","Gaspedaal","Acelerador","Pedał gazu"}},
    {"Avance encendido",{"Ignition advance","Avance allumage","Zündwinkel","Anticipo accensione","Ontstekingsvervroeging","Avanço da ignição","Kąt zapłonu"}},
    {"Lambda banco 1",{"Lambda bank 1","Lambda banc 1","Lambda Bank 1","Lambda bancata 1","Lambda bank 1","Lambda banco 1","Lambda bank 1"}},
    {"Lambda banco 2",{"Lambda bank 2","Lambda banc 2","Lambda Bank 2","Lambda bancata 2","Lambda bank 2","Lambda banco 2","Lambda bank 2"}},
    {"Bateria",{"Battery","Batterie","Batterie","Batteria","Accu","Bateria","Akumulator"}},
    {"Mariposa",{"Throttle","Papillon","Drosselklappe","Farfalla","Gasklep","Borboleta","Przepustnica"}},
    {"Baja presion gasolina",{"Low fuel pressure","Basse pression essence","Kraftstoffniederdruck","Bassa pressione benzina","Lage brandstofdruk","Baixa pressão gasolina","Niskie ciśnienie paliwa"}},
    {"Gasolina",{"Petrol","Essence","Benzin","Benzina","Benzine","Gasolina","Benzyna"}},
    {"Fluidez: 30 imagenes/s",{"Smoothness: 30 pictures/s","Fluidité: 30 images/s","Bildfolge: 30 Bilder/s","Fluidità: 30 immagini/s","Vloeiendheid: 30 beelden/s","Fluidez: 30 imagens/s","Płynność: 30 obrazów/s"}},
    {"Aviso regimen: sin anticipacion",{"Rev warning: no lead","Alerte régime: sans avance","Drehzahlwarnung: ohne Vorlauf","Avviso giri: senza anticipo","Toerenwaarschuwing: niet vooraf","Aviso de rotação: sem avanço","Ostrzeżenie obrotów: bez wyprzedzenia"}},
    {"Aviso regimen: 0,2 s antes",{"Rev warning: 0.2 s ahead","Alerte régime: 0,2 s avant","Drehzahlwarnung: 0,2 s vorher","Avviso giri: 0,2 s prima","Toerenwaarschuwing: 0,2 s vooraf","Aviso de rotação: 0,2 s antes","Ostrzeżenie obrotów: 0,2 s wcześniej"}},
    {"Aviso regimen: 0,4 s antes",{"Rev warning: 0.4 s ahead","Alerte régime: 0,4 s avant","Drehzahlwarnung: 0,4 s vorher","Avviso giri: 0,4 s prima","Toerenwaarschuwing: 0,4 s vooraf","Aviso de rotação: 0,4 s antes","Ostrzeżenie obrotów: 0,4 s wcześniej"}},
    {"Aviso regimen: 0,6 s antes",{"Rev warning: 0.6 s ahead","Alerte régime: 0,6 s avant","Drehzahlwarnung: 0,6 s vorher","Avviso giri: 0,6 s prima","Toerenwaarschuwing: 0,6 s vooraf","Aviso de rotação: 0,6 s antes","Ostrzeżenie obrotów: 0,6 s wcześniej"}},
    {"Aviso regimen: 0,8 s antes",{"Rev warning: 0.8 s ahead","Alerte régime: 0,8 s avant","Drehzahlwarnung: 0,8 s vorher","Avviso giri: 0,8 s prima","Toerenwaarschuwing: 0,8 s vooraf","Aviso de rotação: 0,8 s antes","Ostrzeżenie obrotów: 0,8 s wcześniej"}},
    {"Fluidez: maxima",{"Smoothness: maximum","Fluidité: maximale","Bildfolge: maximal","Fluidità: massima","Vloeiendheid: maximaal","Fluidez: máxima","Płynność: maksymalna"}},
    {"Limitar a 30 imagenes/s",{"Limit to 30 pictures/s","Limiter à 30 images/s","Auf 30 Bilder/s begrenzen","Limita a 30 immagini/s","Beperken tot 30 beelden/s","Limitar a 30 imagens/s","Ogranicz do 30 obrazów/s"}},
    {"Modo noche: activado",{"Night mode: on","Mode nuit: activé","Nachtmodus: ein","Modalità notte: attivata","Nachtmodus: aan","Modo noite: ativado","Tryb nocny: włączony"}},
    {"Modo noche: desactivado",{"Night mode: off","Mode nuit: désactivé","Nachtmodus: aus","Modalità notte: disattivata","Nachtmodus: uit","Modo noite: desativado","Tryb nocny: wyłączony"}},
    {"Modo noche",{"Night mode","Mode nuit","Nachtmodus","Modalità notte","Nachtmodus","Modo noite","Tryb nocny"}},
    {"Presentacion: relojes",{"Layout: gauges","Affichage: cadrans","Anzeige: Rundinstrumente","Aspetto: strumenti","Weergave: meters","Apresentação: mostradores","Układ: zegary"}},
    {"Presentacion: digital",{"Layout: digital","Affichage: numérique","Anzeige: digital","Aspetto: digitale","Weergave: digitaal","Apresentação: digital","Układ: cyfrowy"}},
    {"Presentacion: barras",{"Layout: bars","Affichage: barres","Anzeige: Balken","Aspetto: barre","Weergave: balken","Apresentação: barras","Układ: paski"}},
    {"Presentacion: minima",{"Layout: minimal","Affichage: minimal","Anzeige: minimal","Aspetto: minimo","Weergave: minimaal","Apresentação: mínima","Układ: minimalny"}},
    {"Correccion",{"Correction","Correction","Korrektur","Correzione","Correctie","Correção","Korekta"}},
    {"Diagnosis",{"Diagnostics","Diagnostic","Diagnose","Diagnosi","Diagnose","Diagnóstico","Diagnostyka"}},
    {"Par motor",{"Engine torque","Couple moteur","Motordrehmoment","Coppia motore","Motorkoppel","Binário","Moment obrotowy"}},
    {"Inyeccion",{"Injection","Injection","Einspritzung","Iniezione","Inspuiting","Injeção","Wtrysk"}},
    {"Graficas",{"Charts","Graphiques","Diagramme","Grafici","Grafieken","Gráficos","Wykresy"}},
    {"Admision",{"Intake","Admission","Ansaugluft","Aspirazione","Inlaat","Admissão","Dolot"}},
    {"favorito",{"favorite","favori","Favorit","preferito","favoriet","favorito","ulubiony"}},
    {"Inactiva",{"Inactive","Inactive","Inaktiv","Inattiva","Inactief","Inativa","Nieaktywna"}},
    {"Ajustes",{"Settings","Réglages","Einstellungen","Impostazioni","Instellingen","Definições","Ustawienia"}},
    {"Aceite",{"Oil","Huile","Öl","Olio","Olie","Óleo","Olej"}},
    {"Escape",{"Exhaust","Échappement","Abgas","Scarico","Uitlaat","Escape","Wydech"}},
    {"Hollin",{"Soot","Suies","Ruß","Fuliggine","Roet","Fuligem","Sadza"}},
    {"Ceniza",{"Ash","Cendres","Asche","Cenere","As","Cinza","Popiół"}},
    {"Origen",{"Source","Source","Quelle","Origine","Bron","Origem","Źródło"}},
    {"Activa",{"Active","Active","Aktiv","Attiva","Actief","Ativa","Aktywna"}},
    {"Motor",{"Engine","Moteur","Motor","Motore","Motor","Motor","Silnik"}},
    {"de 3",{"of 3","sur 3","von 3","di 3","van 3","de 3","z 3"}},
    {"CV",{"PS","CV","PS","CV","pk","cv","KM"}},
#ifdef N57_BMW_LIST_TEXT
    {"Desde",{"From","À partir de","Ab","Da","Vanaf","Desde","Od"}},
#endif
};
static int letter(char c){return (c>='a' && c<='z') || (c>='A' && c<='Z');}
static const char *display_text(const char *s,unsigned language,char *out,size_t cap)
{
 size_t i,n=0;
 if(language==N57_SPANISH || !s || !*s)return s;
 while(*s && n+1<cap){
  if(letter(*s)){
   for(i=0;i<sizeof translations/sizeof translations[0];i++){
    const char *key=translations[i].es;
    size_t k;
    if(*s!=*key)continue;
    k=strlen(key);
    if(!strncmp(s,key,k) && !letter(s[k])){
     const char *v=translations[i].to[language?language-1u:0];
     while(*v && n+1<cap)out[n++]=*v++;
     s+=k;break;
    }
   }
   if(i<sizeof translations/sizeof translations[0])continue;
   while(letter(*s) && n+1<cap)out[n++]=*s++;
  }else out[n++]=*s++;
 }
 out[n]=0;
 return out;
}

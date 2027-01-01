/* Short words of the pages: names of the values, of the rows of the panels and their notes. UTF-8, in the order of the languages of
 * text.h. Included by ui.c. page_word() gives them in the characters that the page in front can write. */
#define WORDS (N57_POLISH+1)
static const char *page_word(const char *s);
static const char *word_name(unsigned id)
{
 static const char *const names[WORDS][35]={
  {"RPM","Coolant","Oil","Intake","Atmosphere","Torque","Target boost","Rail","Target rail","Intake air","Air flow",
   "Injection","Exhaust","DPF inlet","DPF pressure","Soot","Ash","Regeneration","Since regen.","Pedal","Cylinder 1",
   "Cylinder 2","Cylinder 3","Cylinder 4","Cylinder 5","Cylinder 6","Ignition","Lambda 1","Lambda 2","Throttle",
   "Wastegate","Low pressure","Boost","Power","Battery"},
  {"RPM","Refrigerante","Aceite","Admisión","Atmosférica","Par motor","Turbo objetivo","Rail","Rail objetivo",
   "Aire admisión","Caudal aire","Inyección","Escape","Entrada DPF","Presión DPF","Hollín","Ceniza","Regeneración",
   "Desde regen.","Acelerador","Cilindro 1","Cilindro 2","Cilindro 3","Cilindro 4","Cilindro 5","Cilindro 6","Avance",
   "Lambda 1","Lambda 2","Mariposa","Wastegate","Baja presión","Turbo","Potencia","Batería"},
  {"Régime","Eau","Huile","Admission","Atmosphère","Couple","Cible turbo","Rail","Cible rail","Air admis","Débit d'air",
   "Injection","Échappement","Entrée FAP","Pression FAP","Suies","Cendres","Régénération","Depuis régén.","Pédale",
   "Cylindre 1","Cylindre 2","Cylindre 3","Cylindre 4","Cylindre 5","Cylindre 6","Avance","Lambda 1","Lambda 2",
   "Papillon","Wastegate","Basse pression","Turbo","Puissance","Batterie"},
  {"Drehzahl","Kühlmittel","Öl","Saugrohr","Luftdruck","Drehmoment","Ladedruck Soll","Raildruck","Raildruck Soll","Ansaugluft",
   "Luftmasse","Einspritzung","Abgas","DPF-Eingang","DPF-Druck","Ruß","Asche","Regeneration","Seit Regen.","Fahrpedal",
   "Zylinder 1","Zylinder 2","Zylinder 3","Zylinder 4","Zylinder 5","Zylinder 6","Zündwinkel","Lambda 1","Lambda 2",
   "Drosselklappe","Wastegate","Niederdruck","Ladedruck","Leistung","Batterie"},
  {"Giri","Acqua","Olio","Aspirazione","Atmosferica","Coppia","Turbo obiettivo","Rail","Rail obiettivo","Aria aspirata",
   "Portata aria","Iniezione","Scarico","Ingresso DPF","Pressione DPF","Fuliggine","Cenere","Rigenerazione","Da rigen.","Pedale",
   "Cilindro 1","Cilindro 2","Cilindro 3","Cilindro 4","Cilindro 5","Cilindro 6","Anticipo","Lambda 1","Lambda 2",
   "Farfalla","Wastegate","Bassa pressione","Turbo","Potenza","Batteria"},
  {"Toerental","Koelvloeistof","Olie","Inlaat","Luchtdruk","Koppel","Doelturbodruk","Rail","Doelraildruk","Inlaatlucht",
   "Luchtstroom","Inspuiting","Uitlaat","DPF-inlaat","DPF-druk","Roet","As","Regeneratie","Sinds regen.","Pedaal",
   "Cilinder 1","Cilinder 2","Cilinder 3","Cilinder 4","Cilinder 5","Cilinder 6","Ontsteking","Lambda 1","Lambda 2",
   "Gasklep","Wastegate","Lage druk","Turbo","Vermogen","Accu"},
  {"Rotação","Água","Óleo","Admissão","Atmosférica","Binário","Turbo alvo","Rail","Rail alvo","Ar admissão","Caudal de ar",
   "Injeção","Escape","Entrada DPF","Pressão DPF","Fuligem","Cinza","Regeneração","Desde regen.","Pedal",
   "Cilindro 1","Cilindro 2","Cilindro 3","Cilindro 4","Cilindro 5","Cilindro 6","Avanço","Lambda 1","Lambda 2",
   "Borboleta","Wastegate","Baixa pressão","Turbo","Potência","Bateria"},
  {"Obroty","Płyn chłodz.","Olej","Dolot","Atmosferyczne","Moment obr.","Doład. zadane","Rail","Rail zadane","Powietrze dol.",
   "Przepływ pow.","Wtrysk","Spaliny","Wlot DPF","Ciśnienie DPF","Sadza","Popiół","Regeneracja","Od regen.","Pedał gazu",
   "Cylinder 1","Cylinder 2","Cylinder 3","Cylinder 4","Cylinder 5","Cylinder 6","Zapłon","Lambda 1","Lambda 2",
   "Przepustnica","Wastegate","Niskie ciśn.","Doładowanie","Moc","Akumulator"}
 };
 if(id==N57_BATTERY)id=34;else if(id>=34u)return ""; /* 34 and 35 are for the log only */
 return id<35u?names[language][id]:"";
}
/* The eight panels: title and rows. */
static const char *const word_block[WORDS][8][5]={
 {{"Sport","Boost","Oil","Coolant","RPM"},{"xDrive","DSC state","Front target","VTG protection",""},
  {"Temperatures","Oil","Coolant","Intake air","DPF inlet"},{"Turbo","Boost","Absolute pressure","Absolute target","Air flow"},
  {"Timing","0-100","100-200","100-0","Peak braking"},{"Shortcuts","Up","Down","iDrive press","Android Auto"},
  {"DPF","Regeneration","Soot","Pressure drop","Since regeneration"},
  {"Injection","Rail pressure","Cylinders 1 / 2","Cylinders 3 / 4","Cylinders 5 / 6"}},
 {{"Sport","Turbo","Aceite","Refrigerante","RPM"},{"xDrive","Estado DSC","Objetivo del.","Protección VTG",""},
  {"Temperaturas","Aceite","Refrigerante","Aire admisión","Entrada DPF"},{"Turbo","Sobrepresión","Presión absoluta","Objetivo absoluto","Caudal aire"},
  {"Tiempos","0-100","100-200","100-0","Pico frenada"},{"Accesos","Arriba","Abajo","Pulsar iDrive","Android Auto"},
  {"DPF","Regeneración","Hollín","Presión diferencial","Desde regeneración"},
  {"Inyección","Presión rail","Cilindros 1 / 2","Cilindros 3 / 4","Cilindros 5 / 6"}},
 {{"Sport","Turbo","Huile","Eau","Régime"},{"xDrive","État DSC","Consigne AV","Protection VTG",""},
  {"Températures","Huile","Eau","Air admis","Entrée FAP"},{"Turbo","Suralimentation","Pression absolue","Cible absolue","Débit d'air"},
  {"Chronos","0-100","100-200","100-0","Pic de frein"},{"Accès","Haut","Bas","Appui iDrive","Android Auto"},
  {"FAP","Régénération","Suies","Pression différentielle","Depuis régénération"},
  {"Injection","Pression rail","Cylindres 1 / 2","Cylindres 3 / 4","Cylindres 5 / 6"}},
 {{"Sport","Ladedruck","Öl","Kühlmittel","Drehzahl"},{"xDrive","DSC-Status","Soll vorne","VTG-Schutz",""},
  {"Temperaturen","Öl","Kühlmittel","Ansaugluft","DPF-Eingang"},{"Turbo","Ladedruck","Absolutdruck","Absolutdruck Soll","Luftmasse"},
  {"Zeiten","0-100","100-200","100-0","Max. Bremsung"},{"Kurzwahl","Hoch","Runter","iDrive drücken","Android Auto"},
  {"DPF","Regeneration","Ruß","Differenzdruck","Seit Regeneration"},
  {"Einspritzung","Raildruck","Zylinder 1 / 2","Zylinder 3 / 4","Zylinder 5 / 6"}},
 {{"Sport","Turbo","Olio","Acqua","Giri"},{"xDrive","Stato DSC","Obiettivo ant.","Protezione VTG",""},
  {"Temperature","Olio","Acqua","Aria aspirata","Ingresso DPF"},{"Turbo","Sovralimentazione","Pressione assoluta","Obiettivo assoluto","Portata aria"},
  {"Tempi","0-100","100-200","100-0","Picco frenata"},{"Accessi","Su","Giù","Premi iDrive","Android Auto"},
  {"DPF","Rigenerazione","Fuliggine","Pressione differenziale","Dalla rigenerazione"},
  {"Iniezione","Pressione rail","Cilindri 1 / 2","Cilindri 3 / 4","Cilindri 5 / 6"}},
 {{"Sport","Turbo","Olie","Koelvloeistof","Toerental"},{"xDrive","DSC-status","Doel voor","VTG-beveiliging",""},
  {"Temperaturen","Olie","Koelvloeistof","Inlaatlucht","DPF-inlaat"},{"Turbo","Turbodruk","Absolute druk","Absoluut doel","Luchtstroom"},
  {"Tijden","0-100","100-200","100-0","Piek remmen"},{"Snelkeuze","Omhoog","Omlaag","iDrive drukken","Android Auto"},
  {"DPF","Regeneratie","Roet","Drukverschil","Sinds regeneratie"},
  {"Inspuiting","Raildruk","Cilinders 1 / 2","Cilinders 3 / 4","Cilinders 5 / 6"}},
 {{"Sport","Turbo","Óleo","Água","Rotação"},{"xDrive","Estado DSC","Alvo dianteiro","Proteção VTG",""},
  {"Temperaturas","Óleo","Água","Ar admissão","Entrada DPF"},{"Turbo","Sobrepressão","Pressão absoluta","Alvo absoluto","Caudal de ar"},
  {"Tempos","0-100","100-200","100-0","Pico travagem"},{"Atalhos","Cima","Baixo","Premir iDrive","Android Auto"},
  {"DPF","Regeneração","Fuligem","Pressão diferencial","Desde regeneração"},
  {"Injeção","Pressão rail","Cilindros 1 / 2","Cilindros 3 / 4","Cilindros 5 / 6"}},
 {{"Sport","Doładowanie","Olej","Płyn chłodzący","Obroty"},{"xDrive","Stan DSC","Cel przód","Ochrona VTG",""},
  {"Temperatury","Olej","Płyn chłodzący","Powietrze dolotu","Wlot DPF"},{"Turbo","Doładowanie","Ciśnienie abs.","Zadane abs.","Przepływ powietrza"},
  {"Czasy","0-100","100-200","100-0","Maks. hamowanie"},{"Skróty","Góra","Dół","Naciśnij iDrive","Android Auto"},
  {"DPF","Regeneracja","Sadza","Różnica ciśnień","Od regeneracji"},
  {"Wtrysk","Ciśnienie rail","Cylindry 1 / 2","Cylindry 3 / 4","Cylindry 5 / 6"}}};
enum {S2_ENGINE,S2_INTAKE,S2_READ_ONLY,S2_SECONDARY,S2_NO_SIGNAL,S2_FILTER,S2_CORRECTIONS,
 S2_BEST,S2_LAST,S2_BACK,S2_ACTIVE,S2_INACTIVE,S2_TIMING,S2_LIST,S2_MEDIA};
static const char *const s2_text[][WORDS]={
 {"Engine","Motor","Moteur","Motor","Motore","Motor","Motor","Silnik"},
 {"Intake","Admisión","Admission","Ansaugung","Aspirazione","Inlaat","Admissão","Dolot"},
 {"Read only","Solo lectura","Lecture seule","Nur Lesezugriff","Sola lettura","Alleen lezen","Só leitura","Tylko odczyt"},
 {"Secondary ECU","ECU secundaria","ECU secondaire","Zweites Steuergerät","ECU secondaria","Tweede ECU","ECU secundária","Dodatkowe ECU"},
 {"Signal unavailable","Dato no disponible","Signal indisponible","Signal nicht verfügbar","Dato non disponibile","Signaal niet beschikbaar","Sinal indisponível","Sygnał niedostępny"},
 {"Particulate filter","Filtro de partículas","Filtre à particules","Partikelfilter","Filtro antiparticolato","Roetfilter","Filtro de partículas","Filtr cząstek"},
 {"Corrections in mg/cycle","Correcciones en mg/ciclo","Corrections en mg/cycle","Korrekturen in mg/Hub","Correzioni in mg/ciclo","Correcties in mg/cyclus","Correções em mg/ciclo","Korekty w mg/cykl"},
 {"Best times","Mejores tiempos","Meilleurs temps","Bestzeiten","Tempi migliori","Beste tijden","Melhores tempos","Najlepsze czasy"},
 {"Last times","Últimos tiempos","Derniers temps","Letzte Zeiten","Ultimi tempi","Laatste tijden","Últimos tempos","Ostatnie czasy"},
 {"Back through the BMW menu","Volver por el menú BMW","Retour via le menu BMW","Zurück über das BMW-Menü","Ritorno dal menu BMW","Terug via het BMW-menu","Voltar pelo menu BMW","Powrót przez menu BMW"},
 {"Active","Activa","Active","Aktiv","Attiva","Actief","Ativa","Aktywna"},
 {"Inactive","Inactiva","Inactive","Inaktiv","Inattiva","Inactief","Inativa","Nieaktywna"},
 {"Timing","Tiempos","Chronos","Zeiten","Tempi","Tijden","Tempos","Czasy"},
 {"BMW list","Lista BMW","Liste BMW","BMW-Liste","Lista BMW","BMW-lijst","Lista BMW","Lista BMW"},
 {"Multimedia","Multimedia","Multimedia","Multimedia","Multimedia","Multimedia","Multimédia","Multimedia"}
};
#define S2T(id) page_word(s2_text[id][language])
/* The xDrive panel of the E series: its first and third rows, a fault of the clutch, and when no unit answers in any car. */
static const char *const word_drive_e[WORDS][4]={
 {"Front torque","Clutch","Fault","No xDrive unit answers"},{"Par delantero","Embrague","Fallo","Ninguna unidad xDrive responde"},
 {"Couple AV","Embrayage","Défaut","Aucun calculateur xDrive ne répond"},{"Moment vorne","Kupplung","Fehler","Kein xDrive-Steuergerät antwortet"},
 {"Coppia ant.","Frizione","Guasto","Nessuna centralina xDrive risponde"},{"Koppel voor","Koppeling","Storing","Geen xDrive-regeleenheid antwoordt"},
 {"Binário diant.","Embraiagem","Falha","Nenhuma unidade xDrive responde"},{"Moment przód","Sprzęgło","Usterka","Żaden sterownik xDrive nie odpowiada"}};
/* The usual name of a row of a panel. e: the car has a transfer case of the E series. */
static const char *block_word(unsigned panel,unsigned row,unsigned e)
{return e && panel==2 && (row==1 || row==3)?word_drive_e[language][row/2]:word_block[language][panel-1][row];}
/* Torque and power while the car drives the engine. */
static const char *const word_down[WORDS][2]={{"Engine braking","Recovery"},{"Freno motor","Recuperación"},{"Frein moteur","Récupération"},
 {"Motorbremse","Rekuperation"},{"Freno motore","Recupero"},{"Motorrem","Recuperatie"},{"Travão motor","Recuperação"},{"Hamowanie siln.","Odzysk"}};

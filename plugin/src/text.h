/* CIC languages: every one but Spanish and French shows English. */
enum {N57_ENGLISH,N57_SPANISH,N57_FRENCH};
/* French carries its accents here; the LVGL fonts have none, so ui.c takes them off. */
/* Display only. Preserve wire values, numeric fields, units and unknown PRG text. */
#include <string.h>
static const struct {const char *es,*en,*fr;} translations[]={
    {"Volver a las pantallas de serie","Back to the standard screens","Revenir aux \xc3\xa9""crans d'origine"},
#ifdef N57_BMW_LIST_TEXT /* menu entry and BMW lists */
    {"Este motor no da estos valores","This engine does not provide these values","Ce moteur ne fournit pas ces valeurs"},
    {"No se pudo iniciar el servicio","Could not start service","Impossible de d\xc3\xa9marrer le service"},
    {"Segunda centralita de motor","Second engine ECU","Second calculateur moteur"},
    {"Vista grafica","Graphic view","Vue graphique"},
    {"Registro CSV","CSV log","Journal CSV"},
    {"Inactiva","Inactive","Inactive"},
    {"Averias","Fault codes","D\xc3\xa9""fauts"},
    {"Volver","Back","Retour"},
    {"AVISO","WARNING","ALERTE"},
#endif
    {"DPF","DPF","FAP"},
    {"mg/ciclo","mg/cycle","mg/cycle"},
    {"Arriba/abajo: indicador   Der: asignar favorito   Izq: cambiar hueco","Up/down: gauge   Right: set favorite   Left: change slot","Haut/bas: indicateur   Droite: favori   Gauche: changer de place"},
    {"Falta perfil ECU verificado / no se consulta el motor","No verified ECU profile / engine not queried","Aucun profil ECU v\xc3\xa9rifi\xc3\xa9 / moteur non interrog\xc3\xa9"},
    {"Trabajo ECU rechazado / reintentando identificacion","ECU job rejected / retrying identification","Lecture refus\xc3\xa9""e par l'ECU / nouvelle identification"},
    {"Escala normalizada 0-100%  /  ventana de 5 minutos","Normalized scale 0-100%  /  5-minute window","\xc3\x89""chelle normalis\xc3\xa9""e 0-100%  /  fen\xc3\xaatre de 5 minutes"},
    {"Conexion ECU perdida / reintentando identificacion","ECU disconnected / retrying identification","Liaison ECU perdue / nouvelle identification"},
    {"Registro detenido: almacenamiento no disponible","Logging stopped: storage unavailable","Journal arr\xc3\xaat\xc3\xa9: stockage indisponible"},
    {"Sin respuesta de la ECU / poner contacto","No reply from the ECU / switch the ignition on","Pas de r\xc3\xa9ponse de l'ECU / mettre le contact"},
    {"Servicio de diagnosis no disponible","Diagnosis service unavailable","Service de diagnostic indisponible"},
    {"Identificando ECU","Identifying ECU","Identification de l'ECU"},
    {"ECU identificada / valores de solo lectura","ECU identified / read-only data","ECU identifi\xc3\xa9""e / lecture seule"},
    {"Operacion anterior pendiente de confirmar","Previous operation pending","Op\xc3\xa9ration pr\xc3\xa9""c\xc3\xa9""dente en attente"},
    {"Registro desactivado: error de escritura","Logging disabled: write error","Journal d\xc3\xa9sactiv\xc3\xa9: erreur d'\xc3\xa9""criture"},
    {"ECU sin perfil de lectura compatible","No compatible ECU read profile","Aucun profil de lecture compatible"},
    {"Registros exportados a USB / CFW_DATA","Logs exported to USB / CFW_DATA","Journaux export\xc3\xa9s vers USB / CFW_DATA"},
    {"No se pudieron exportar registros","Could not export logs","Impossible d'exporter les journaux"},
#ifndef N57_PRODUCTION
    {"DEMO - sin conexion al vehiculo","DEMO - vehicle offline","DEMO - v\xc3\xa9hicule non connect\xc3\xa9"},
#endif
    {"No se pudieron guardar ajustes","Could not save settings","Impossible d'enregistrer les r\xc3\xa9glages"},
    {"Sin identificacion verificada","Identity not verified","Identit\xc3\xa9 non v\xc3\xa9rifi\xc3\xa9""e"},
    {"AVISO PERSONAL / refrigerante","CUSTOM WARNING / coolant","ALERTE PERSONNELLE / eau"},
    {"Reiniciar maximos de sesion","Reset session peaks","Effacer les maximums de session"},
    {"Aviso personal refrigerante","Coolant warning","Alerte eau"},
    {"Falta perfil ECU verificado","No verified ECU profile","Aucun profil ECU v\xc3\xa9rifi\xc3\xa9"},
#ifndef N57_PRODUCTION
    {"N57 3.0 / datos simulados","N57 3.0 / simulated data","N57 3.0 / donn\xc3\xa9""es simul\xc3\xa9""es"},
#endif
    {"Registro CSV: desactivado","CSV logging: off","Journal CSV: d\xc3\xa9sactiv\xc3\xa9"},
    {"Exportar registros a USB","Export logs to USB","Exporter les journaux vers USB"},
    {"Importar pantallas del USB","Import screens from USB","Importer les \xc3\xa9""crans depuis l'USB"},
    {"no hay CFW_DATA/cic-studio-s2/screens.txt","no CFW_DATA/cic-studio-s2/screens.txt","pas de CFW_DATA/cic-studio-s2/screens.txt"},
    {"no es un fichero de pantallas","not a screens file","pas un fichier d'\xc3\xa9""crans"},
    {"pantallas importadas","screens imported","\xc3\xa9""crans import\xc3\xa9s"},
    {"pantallas de serie","standard screens","\xc3\xa9""crans d'origine"},
    {"Configuracion: M Sport azul","Screens: M Sport blue","Configuration: M Sport bleu"},
    {"Configuracion: M Sport ambar","Screens: M Sport amber","Configuration: M Sport ambre"},
    {"Configuracion: importada","Screens: imported","Configuration: import\xc3\xa9""e"},
    {"no se pudo guardar","could not save","enregistrement impossible"},
    {"fichero demasiado grande","file too large","fichier trop grand"},
    {"palabra desconocida","unknown word","mot inconnu"},
    {"valor desconocido","unknown value","valeur inconnue"},
    {"numero incorrecto","wrong number","nombre incorrect"},
    {"fuera de la pantalla","outside the screen","hors de l'\xc3\xa9""cran"},
    {"encima de otro elemento","on top of another item","superpos\xc3\xa9 \xc3\xa0 un autre \xc3\xa9l\xc3\xa9ment"},
    {"escala incorrecta","wrong scale","\xc3\xa9""chelle incorrecte"},
    {"demasiados elementos","too many items","trop d'\xc3\xa9l\xc3\xa9ments"},
    {"titulo incorrecto","wrong title","titre incorrect"},
    {"falta contenido","something is missing","contenu manquant"},
    {"linea fuera de lugar","line in the wrong place","ligne mal plac\xc3\xa9""e"},
    {"linea","line","ligne"},
    {"AVISO PERSONAL / aceite","CUSTOM WARNING / oil","ALERTE PERSONNELLE / huile"},
    {"Registro CSV: activado","CSV logging: on","Journal CSV: activ\xc3\xa9"},
    {"AVISO PERSONAL / turbo","CUSTOM WARNING / boost","ALERTE PERSONNELLE / turbo"},
    {"Aviso personal aceite","Oil warning","Alerte huile"},
    {"Sin maximo registrado","No peak recorded","Aucun maximum enregistr\xc3\xa9"},
    {"Aviso personal turbo","Boost warning","Alerte turbo"},
    {"Turbo objetivo abs.","Target boost (abs.)","Turbo cible abs."},
    {"ECU sin identificar","ECU not identified","ECU non identifi\xc3\xa9""e"},
    {"Desde regeneracion","Since regeneration","Depuis r\xc3\xa9g\xc3\xa9n\xc3\xa9ration"},
    {"Admision absoluta","Intake pressure (abs.)","Admission absolue"},
    {"Potencia estimada","Estimated power","Puissance estim\xc3\xa9""e"},
    {"Maximo de sesion","Session peak","Maximum de session"},
    {"Diferencial DPF","DPF pressure drop","Diff\xc3\xa9rentiel FAP"},
    {"Diferencial DPF filtrado","DPF pressure drop filtered","Diff\xc3\xa9rentiel FAP filtr\xc3\xa9"},
    {"Diferencial DPF sin corregir","DPF pressure drop uncorrected","Diff\xc3\xa9rentiel FAP non corrig\xc3\xa9"},
    {"Turbo relativo","Boost (gauge)","Turbo relatif"},
    {"Rail objetivo","Target rail pressure","Rail cible"},
    {"Refrigerante","Coolant","Eau"},
    {"Potencia: CV","Power: PS","Puissance: CV"},
    {"Potencia: kW","Power: kW","Puissance: kW"},
    {"Atmosferica","Atmospheric pressure","Atmosph\xc3\xa9rique"},
    {"Caudal aire","Air flow","D\xc3\xa9""bit d'air"},
    {"Entrada DPF","DPF inlet","Entr\xc3\xa9""e FAP"},
    {"Regenerando","Regeneration","R\xc3\xa9g\xc3\xa9n\xc3\xa9ration"},
    {"TURBO / BAR","BOOST / BAR","TURBO / BAR"},
    {"desactivado","off","d\xc3\xa9sactiv\xc3\xa9""e"},
    {"Conduccion","Driving","Conduite"},
    {"Acelerador","Accelerator","Acc\xc3\xa9l\xc3\xa9rateur"},
    {"Avance encendido","Ignition advance","Avance allumage"},
    {"Lambda banco 1","Lambda bank 1","Lambda banc 1"},
    {"Lambda banco 2","Lambda bank 2","Lambda banc 2"},
    {"Mariposa","Throttle","Papillon"},
    {"Baja presion gasolina","Low fuel pressure","Basse pression essence"},
    {"Gasolina","Petrol","Essence"},
    {"Fluidez: 30 imagenes/s","Smoothness: 30 pictures/s","Fluidit\xc3\xa9: 30 images/s"},
    {"Aviso regimen: sin anticipacion","Rev warning: no lead","Alerte r\xc3\xa9gime: sans avance"},
    {"Aviso regimen: 0,2 s antes","Rev warning: 0.2 s ahead","Alerte r\xc3\xa9gime: 0,2 s avant"},
    {"Aviso regimen: 0,4 s antes","Rev warning: 0.4 s ahead","Alerte r\xc3\xa9gime: 0,4 s avant"},
    {"Aviso regimen: 0,6 s antes","Rev warning: 0.6 s ahead","Alerte r\xc3\xa9gime: 0,6 s avant"},
    {"Aviso regimen: 0,8 s antes","Rev warning: 0.8 s ahead","Alerte r\xc3\xa9gime: 0,8 s avant"},
    {"Fluidez: maxima","Smoothness: maximum","Fluidit\xc3\xa9: maximale"},
    {"Limitar a 30 imagenes/s","Limit to 30 pictures/s","Limiter \xc3\xa0 30 images/s"},
    {"Modo noche: activado","Night mode: on","Mode nuit: activ\xc3\xa9"},
    {"Modo noche: desactivado","Night mode: off","Mode nuit: d\xc3\xa9sactiv\xc3\xa9"},
    {"Modo noche","Night mode","Mode nuit"},
    {"Presentacion: relojes","Layout: gauges","Affichage: cadrans"},
    {"Presentacion: digital","Layout: digital","Affichage: num\xc3\xa9rique"},
    {"Presentacion: barras","Layout: bars","Affichage: barres"},
    {"Presentacion: minima","Layout: minimal","Affichage: minimal"},
    {"Correccion","Correction","Correction"},
    {"Diagnosis","Diagnostics","Diagnostic"},
    {"Par motor","Engine torque","Couple moteur"},
    {"Inyeccion","Injection","Injection"},
    {"Graficas","Charts","Graphiques"},
    {"Admision","Intake","Admission"},
    {"favorito","favorite","favori"},
    {"Inactiva","Inactive","Inactive"},
    {"Mariposa","Throttle","Papillon"},
    {"Ajustes","Settings","R\xc3\xa9glages"},
    {"Aceite","Oil","Huile"},
    {"Escape","Exhaust","\xc3\x89""chappement"},
    {"Hollin","Soot","Suies"},
    {"Ceniza","Ash","Cendres"},
    {"Origen","Source","Source"},
    {"Activa","Active","Active"},
    {"Motor","Engine","Moteur"},
    {"de 3","of 3","sur 3"},
    {"CV","PS","CV"},
#ifdef N57_BMW_LIST_TEXT
    {"Desde","From","\xc3\x80 partir de"},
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
     const char *v=language==N57_FRENCH?translations[i].fr:translations[i].en;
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

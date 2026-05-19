/*
  ==============================================================================

    ParamInfoDatabase.cpp

  ==============================================================================
*/

#include "ParamInfoDatabase.h"

namespace ParamInfoDatabase {

static const std::vector<ComponentInfo>& getAllComponents()
{
    static const std::vector<ComponentInfo> all = {

        // ============= OSCILLATOR =============
        {
            "OSC", "Oscillator",
            "El oscilador es la fuente del sonido. Genera una forma de onda con un timbre y una frecuencia concretos. Todo lo que viene despues (mixer, filtro, envelope, efectos) solo modela lo que el oscilador produce. Tu sintetizador tiene dos osciladores independientes (OSC1 y OSC2) mas un sub-oscilador.",
            {
                {
                    "WAVETYPE", "Wave Type",
                    "La forma de onda determina el timbre puro del oscilador. Cada una tiene una distribucion distinta de armonicos (multiplos de la frecuencia fundamental).",
                    "", "",
                    "Saw para leads y bajos clasicos. Sine para sub-bajos limpios. Pulse modulado por LFO da el sonido tipico de pads vintage.",
                    {
                        { "Sine",     "Tono puro, solo la fundamental. Suave y redondo. Ideal para sub-bajos limpios, leads etereos o como portador en FM." },
                        { "Triangle", "Armonicos impares que decaen rapido. Sonido dulce y nasal, parecido a una flauta." },
                        { "Saw",      "Todos los armonicos. Brillante y rico, el clasico de los synths analogicos. Para leads, bajos, pads y supersaws." },
                        { "Square",   "Solo armonicos impares. Hueco, recuerda a un clarinete o videojuego de 8 bits." },
                        { "Pulse",    "Como Square pero con ancho de pulso ajustable. Modulado con un LFO da el efecto PWM." },
                        { "Noise",    "Ruido blanco. Sin tono. Para percusion, viento, atmosferas o anadir 'aire' a otra onda." }
                    }
                },
                {
                    "OCTAVE", "Octave",
                    "Desplaza el oscilador en octavas enteras. Cada paso duplica o divide la frecuencia por 2.",
                    "Sonido mas agudo, con mas brillo y presencia en agudos.",
                    "Sonido mas grave, con mas cuerpo en los bajos.",
                    "Coloca OSC2 una octava debajo de OSC1 para un sonido mas gordo, o una arriba para anadir brillo.",
                    {}
                },
                {
                    "SEMI", "Semitone",
                    "Desplaza en semitonos. 12 semitonos = 1 octava.",
                    "Sube la afinacion en semitonos. Combinaciones musicales utiles: +7 (quinta justa), +5 (cuarta), +3/+4 (terceras menor/mayor).",
                    "Baja la afinacion. Mismas combinaciones en negativo.",
                    "OSC2 a +7 semitonos sobre OSC1 produce un sonido tipo organo de quintas, muy epico.",
                    {}
                },
                {
                    "FINE", "Fine Tune",
                    "Desafinacion fina en centesimas de semitono (cents). 100 cents = 1 semitono.",
                    "Sube la afinacion ligeramente. Con OSC1 y OSC2 desafinados unos pocos cents aparecen batidos que dan grosor.",
                    "Baja la afinacion. Mismo efecto en sentido contrario.",
                    "5-15 cents entre OSC1 y OSC2 es el truco clasico para que un synth suene 'ancho'. Por encima de 30 cents empieza a sonar deliberadamente desafinado.",
                    {}
                },
                {
                    "PW", "Pulse Width",
                    "Ancho del pulso. Solo afecta si la forma de onda es Pulse: define que porcentaje del ciclo esta arriba.",
                    "Pulso mas asimetrico. Cerca de 0.95 el timbre se vuelve nasal y agudo.",
                    "Pulso muy delgado. Cerca de 0.05 el timbre es muy nasal y brillante.",
                    "0.5 = onda cuadrada perfecta. Modulalo con un LFO triangle lento para el efecto PWM clasico de pads.",
                    {}
                }
            }
        },

        // ============= MIXER =============
        {
            "MIXER", "Mixer",
            "El mixer combina los osciladores OSC1 y OSC2 y anade el sub-oscilador. No es solo una suma: el modo de combinacion (Mix, Ring, Sync, FM) cambia radicalmente el sonido resultante.",
            {
                {
                    "OSC_MODE", "Mode",
                    "Como se combinan OSC1 y OSC2 dentro del mixer.",
                    "", "",
                    "Empieza con Mix. Ring para campanas o robots. Sync para leads con caracter. FM para timbres digitales.",
                    {
                        { "Mix",  "Suma ponderada. OSC1 y OSC2 suenan a la vez segun el control Osc Mix. El modo estandar." },
                        { "Ring", "OSC1 multiplicado por OSC2. Genera frecuencias suma y diferencia. Sonido metalico e inarmonico, perfecto para campanas o FX." },
                        { "Sync", "Hard sync. OSC1 (master) resetea la fase de OSC2 (slave) cada ciclo. Con OSC2 mas agudo que OSC1, sonido 'lead chillon' tipo Van Halen o Moog." },
                        { "FM",   "OSC2 modula la fase de OSC1. Genera espectros muy ricos e inarmonicos, sonido tipo DX7. Intensidad controlada por FM Amount." }
                    }
                },
                {
                    "OSC_MIX", "Osc Mix",
                    "Balance entre OSC1 y OSC2. Solo aplica en modos Mix y Sync.",
                    "Mas OSC2 (a la derecha del todo, solo OSC2).",
                    "Mas OSC1 (a la izquierda del todo, solo OSC1).",
                    "0.5 = a partes iguales. En Ring y FM este parametro no se aplica.",
                    {}
                },
                {
                    "FM_AMOUNT", "FM Amount",
                    "Intensidad de la modulacion de frecuencia. Solo activa en modo FM.",
                    "Mas FM. Aparecen bandas laterales (sidebands) alrededor de la portadora. Sonido cada vez mas metalico y complejo.",
                    "Menos FM. A 0, solo se oye OSC1 limpio.",
                    "Asigna Mod Env -> FM Amt con depth positivo y decay corto para el clasico FM bell brillante que decae.",
                    {}
                },
                {
                    "SUB_WAVE", "Sub Wave",
                    "Forma de onda del sub-oscilador, que toca una octava por debajo de la nota.",
                    "", "",
                    "Sine es la opcion mas limpia y profunda. Square anade armonicos al grave.",
                    {}
                },
                {
                    "SUB_LEVEL", "Sub Level",
                    "Nivel del sub-oscilador, mezclado con OSC1 y OSC2.",
                    "Mas peso en los graves. Tipico de bajos electronicos.",
                    "Menos sub. A 0 esta inactivo.",
                    "0.3-0.7 anade cuerpo que se nota en sistemas grandes. Para pads suele estar a 0.",
                    {}
                }
            }
        },

        // ============= LFO =============
        {
            "LFO", "Low Frequency Oscillator",
            "Un LFO es un oscilador lento. Su senial no se escucha directamente, sino que se usa para MODULAR otros parametros (pitch, pulse width, amplitud, cutoff del filtro...). Las modulaciones dan movimiento al sonido (vibrato, tremolo, barridos, PWM). Tienes dos LFOs independientes.",
            {
                {
                    "_WAVE", "Wave",
                    "Define el tipo de movimiento que produce el LFO.",
                    "", "",
                    "Sine y Triangle para movimientos suaves. Square para tremolos bruscos. S&H para pitches o filtros aleatorios.",
                    {
                        { "Sine",     "Modulacion suave y simetrica. Vibrato natural, tremolo organico." },
                        { "Triangle", "Similar al seno pero con cambio mas lineal. Ideal para PWM y barridos suaves." },
                        { "Saw",      "Subida progresiva, caida instantanea. Barridos repetitivos que reinician." },
                        { "Square",   "Salto brusco entre dos valores. Tremolos ritmicos, efectos robotizados, trino." },
                        { "S&H",      "Sample & Hold: valores aleatorios escalonados. Sonidos tipo computer, pitches o filtros aleatorios." }
                    }
                },
                {
                    "_RATE", "Rate",
                    "Velocidad del LFO en Hertz (ciclos por segundo).",
                    "Mas rapido. A 5-8 Hz suena a vibrato natural. Por encima de 15 Hz entra en zona audible (casi FM).",
                    "Mas lento. Por debajo de 1 Hz son barridos muy lentos, un ciclo cada varios segundos.",
                    "Vibrato natural: 5-6 Hz. PWM: 0.2-0.5 Hz. Auto-wah ritmico: 1-3 Hz.",
                    {}
                },
                {
                    "_DEPTH", "Depth",
                    "Cantidad de modulacion enviada al destino.",
                    "Mas modulacion. Efecto mas marcado.",
                    "Menos modulacion. A 0 el LFO no afecta a nada (aunque siga corriendo internamente).",
                    "Vibrato sutil: 0.05-0.1. PWM expresivo: 0.5-0.8. Para barridos amplios: 1.0.",
                    {}
                },
                {
                    "_DEST", "Destination",
                    "Que parametro del synth modula el LFO.",
                    "", "",
                    "Pitch + Sine = vibrato. Cutoff + Sine = auto-wah. PW + Triangle lento = PWM clasico.",
                    {
                        { "None",      "Desactivado. El LFO sigue oscilando internamente pero no afecta a nada." },
                        { "Pitch",     "Modula la afinacion de ambos osciladores. Sine + rate bajo = vibrato. Square = trino." },
                        { "Osc1 PW",   "Modula el pulse width del oscilador 1. Con Pulse + LFO triangle a 0.3 Hz = PWM clasico." },
                        { "Osc2 PW",   "Modula el pulse width del oscilador 2." },
                        { "Amp",       "Modula el volumen. Sine = tremolo natural. Square = corte ritmico." },
                        { "Mix",       "Modula la mezcla OSC1/OSC2. Cambios ciclicos de timbre." },
                        { "FM Amt",    "Solo en modo FM. Modula la intensidad de la FM, espectros que respiran." },
                        { "Cutoff",    "Modula el cutoff del filtro. Wah automatico, sweeps ciclicos." },
                        { "Reso",      "Modula la resonancia del filtro. Caracter del filtro que cambia ciclicamente." }
                    }
                }
            }
        },

        // ============= AMP ENVELOPE =============
        {
            "AMP_ENV", "Amp Envelope",
            "El envelope ADSR de amplitud controla como evoluciona el VOLUMEN de cada nota a lo largo del tiempo. Tiene cuatro fases: Attack (subida), Decay (caida al sustain), Sustain (nivel mantenido) y Release (caida final al soltar la tecla). Es lo que diferencia un sonido percusivo de un pad sostenido.",
            {
                {
                    "ATTACK", "Attack",
                    "Tiempo desde que pulsas la tecla hasta que el volumen llega al maximo.",
                    "Attack mas lento. El sonido entra suavemente. Tipico de pads y strings (1-3 s).",
                    "Attack mas rapido. A 0.001 s es practicamente instantaneo: sonidos percusivos tipo pluck.",
                    "Pad o strings: 1-3 s. Lead: 0.005-0.05 s. Pluck o percusion: 0.001-0.005 s.",
                    {}
                },
                {
                    "DECAY", "Decay",
                    "Tiempo desde el pico (tras attack) hasta el nivel de Sustain.",
                    "Decay mas lento. Caida tras el attack mas suave.",
                    "Decay mas rapido. Caida brusca. Si Sustain=0, define cuanto dura la nota.",
                    "Si Sustain esta al maximo este parametro no se nota. Para plucks: decay corto + sustain bajo.",
                    {}
                },
                {
                    "SUSTAIN", "Sustain",
                    "Nivel al que se mantiene la nota mientras pulsas la tecla.",
                    "Volumen mantenido alto. Tipico de organo, pads, sostenidos.",
                    "Volumen mantenido bajo. A 0 la nota se apaga tras decay: perfecto para plucks/percusion (piano, marimba).",
                    "1.0 = sonido mantenido (pads, leads). 0.0 = sonido percusivo (puede ignorar Decay).",
                    {}
                },
                {
                    "RELEASE", "Release",
                    "Tiempo desde que sueltas la tecla hasta que el volumen llega a 0.",
                    "El sonido tarda mas en apagarse al soltar. Crea una 'cola' que se evapora.",
                    "El sonido se corta en seco al soltar.",
                    "Release largo (1-3 s) para pads y leads atmosfericos. Release corto (0.1-0.3 s) para bajos y plucks.",
                    {}
                }
            }
        },

        // ============= FILTER =============
        {
            "FILTER", "Filter",
            "El filtro modifica el contenido en frecuencias de la senial: deja pasar unas frecuencias y atenua otras. Es el corazon del sintetizador subtractivo: con un mismo oscilador puedes hacer mil timbres distintos solo cambiando el filtro. Tienes un filtro por voz, modulable por LFOs y Mod Env.",
            {
                {
                    "FILTER_TYPE", "Type",
                    "Define que rango de frecuencias deja pasar el filtro.",
                    "", "",
                    "LP es el clasico de synths analogicos. HP para clarificar pads. BP para sonidos 'telefonicos'. Notch + LFO da phasers.",
                    {
                        { "LP",    "Low-pass: deja pasar las frecuencias por debajo del cutoff y recorta las altas. Oscurece el sonido. El mas usado." },
                        { "HP",    "High-pass: al reves, recorta las bajas. Util para clarificar pads que tienen demasiado grave." },
                        { "BP",    "Band-pass: solo deja pasar una banda alrededor del cutoff. Suena 'telefonico' o 'enwah'." },
                        { "Notch", "Corta una banda estrecha en lugar de dejarla pasar. Util para crear movimiento tipo phaser cuando se modula el cutoff." }
                    }
                },
                {
                    "FILTER_CUTOFF", "Cutoff",
                    "Frecuencia de corte del filtro. En LP es la frecuencia desde la que se empiezan a recortar las altas; en HP, las bajas.",
                    "Mas armonicos pasan. El sonido se vuelve mas brillante.",
                    "Menos armonicos pasan. El sonido se vuelve mas oscuro o velado.",
                    "Modula esto con Mod Env (dest=Cutoff, depth+) para el 'filter envelope' clasico: cada nota empieza brillante y se cierra.",
                    {}
                },
                {
                    "FILTER_RES", "Resonance",
                    "Realce alrededor de la frecuencia de corte. Tecnicamente es el factor Q del filtro.",
                    "Pico cada vez mas marcado en el cutoff. Cerca del maximo el filtro autooscila: genera un tono propio.",
                    "Filtro suave, sin enfasis. Curva natural.",
                    "Resonance media (2-4) anade caracter. Maxima resonance es para efectos extremos o filtros auto-oscilantes.",
                    {}
                },
                {
                    "FILTER_DRIVE", "Drive",
                    "Saturacion tipo analogica antes del filtro. Anade armonicos y comprime la dinamica.",
                    "Sonido mas grueso, agresivo, con mas presencia. A maximo, distorsion notable.",
                    "Sin saturacion, sonido limpio.",
                    "Drive ligero (2-3) en bajos para darles cuerpo. Combinado con resonance alta suena muy agresivo.",
                    {}
                },
                {
                    "FILTER_KEYTRACK", "Key Track",
                    "Seguimiento de teclado. Hace que el cutoff suba o baje siguiendo la nota tocada.",
                    "Cada nota mas aguda abre el filtro proporcionalmente. A 1.0 el cutoff sigue perfectamente el pitch.",
                    "Cutoff fijo independientemente de la nota.",
                    "Activa key track (0.5-1.0) si quieres que las notas agudas no suenen apagadas. Util en leads.",
                    {}
                }
            }
        },

        // ============= MASTER =============
        {
            "MASTER", "Master / Voice",
            "Master / Voice controla aspectos globales y de gestion de voces: volumen total, sensibilidad a la velocidad MIDI, deslizamiento entre notas (portamento), modo de polifonia y la capa de unison (varias voces apiladas por nota).",
            {
                {
                    "MASTER_GAIN", "Gain",
                    "Volumen general de salida del plugin.",
                    "Mas volumen. Cuidado al pasar 0.9: puede saturar.",
                    "Menos volumen. A 0 no se oye nada.",
                    "0.7 es un buen punto de partida. Si activas FX o el filtro con drive, baja un poco para compensar.",
                    {}
                },
                {
                    "VEL_SENS", "Velocity Sens",
                    "Cuanto afecta la fuerza con la que pulsas la tecla MIDI al volumen.",
                    "Velocity mas influyente. A 1.0, notas suaves quedan casi silenciosas y notas fuertes a maximo (expresividad tipo piano).",
                    "Velocity menos influyente. A 0 todas las notas suenan igual de fuerte (tipico de bajos, leads sin dinamica).",
                    "0.5 da un comportamiento natural. 1.0 para sonidos muy expresivos. 0 para bajos donde todas las notas deben sonar igual.",
                    {}
                },
                {
                    "GLIDE", "Glide",
                    "Tiempo de deslizamiento (portamento) entre notas. La afinacion no salta, se interpola.",
                    "Mas tiempo de glide. Notas que se 'deslizan' lentamente entre si. Tipico de bajos reggae, leads de TB-303.",
                    "Menos glide. A 0 las notas saltan instantaneamente (sin portamento).",
                    "0.05-0.2 s para glide expresivo. Funciona mejor en Mono/Legato. En Poly cada voz tiene su glide propio.",
                    {}
                },
                {
                    "VOICE_MODE", "Voice Mode",
                    "Modo de polifonia del sintetizador.",
                    "", "",
                    "Poly para acordes y pads. Mono y Legato para leads y bajos expresivos.",
                    {
                        { "Poly",   "Polifonico. Cada nota usa una voz independiente. Puedes tocar acordes." },
                        { "Mono",   "Monofonico. Una sola voz a la vez. Cada nueva nota retriguerea las envolventes (ataque audible)." },
                        { "Legato", "Como Mono, pero NO retriguerea las envolventes si la nota anterior aun suena. Permite frasear fluidamente." }
                    }
                },
                {
                    "UNISON_VOICES", "Unison Voices",
                    "Numero de voces apiladas por nota (1-7). Cada voz reproduce el mismo sonido ligeramente desafinada.",
                    "Mas voces = sonido mas 'gordo' y ancho. A 7 voces tienes el clasico 'supersaw' de trance.",
                    "Menos voces. A 1 no hay unison (una sola voz pura).",
                    "3-5 voces da grosor sin saturar. 7 para sonidos masivos. CPU sube proporcionalmente.",
                    {}
                },
                {
                    "UNISON_DETUNE", "Unison Detune",
                    "Cuanto se desafinan entre si las voces de unison, en cents.",
                    "Mas detune. Sonido mas ancho, mas movimiento. A 50 cents puede sonar deliberadamente roto y agresivo.",
                    "Menos detune. A 0 todas las voces suenan iguales y el unison no aporta nada.",
                    "10-20 cents da grosor sin que suene desafinado. 40-50 para sonidos agresivos tipo neuro.",
                    {}
                },
                {
                    "UNISON_SPREAD", "Unison Spread",
                    "Spread estereo de las voces de unison: las desplaza en el panorama L/R.",
                    "Mas separacion estereo. Voces que ocupan mas anchura panoramica.",
                    "Menos separacion. A 0 todas las voces tocan en mono.",
                    "0.5-1.0 para pads y leads anchos. Funciona mejor con varias voces de unison y detune > 0.",
                    {}
                }
            }
        },

        // ============= CHORUS =============
        {
            "CHORUS", "Chorus",
            "El chorus crea la ilusion de varios instrumentos tocando la misma nota. Internamente duplica la senial con un pequeno retardo modulado por un LFO, generando desafinaciones sutiles que dan grosor y espacio. Util para anadir 'aire' a leads y pads.",
            {
                {
                    "CHORUS_ON", "On/Off",
                    "Activa o desactiva el chorus.",
                    "", "",
                    "Cuando esta apagado el bloque se ve atenuado y no consume CPU.",
                    {}
                },
                {
                    "CHORUS_RATE", "Rate",
                    "Velocidad del LFO interno del chorus, en Hz.",
                    "Mas rapido. Por encima de 4 Hz suena casi a vibrato.",
                    "Mas lento. Por debajo de 0.5 Hz es un movimiento suave casi imperceptible.",
                    "1-2 Hz para chorus clasico. 0.3-0.6 Hz para algo mas suave tipo 'ensemble'.",
                    {}
                },
                {
                    "CHORUS_DEPTH", "Depth",
                    "Cantidad de desafinacion. Cuanto mas profundo, mas marcado el efecto.",
                    "Mas detune, sonido mas 'wow'.",
                    "Menos detune. A 0 el chorus no afecta a nada.",
                    "0.3-0.5 para chorus sutil. 0.7+ para efectos pronunciados.",
                    {}
                },
                {
                    "CHORUS_FB", "Feedback",
                    "Realimentacion: cuanto del sonido procesado vuelve a la entrada.",
                    "Mas resonancia metalica. A partir de 0.5 empieza a sonar tipo flanger.",
                    "Sin realimentacion. Chorus puro.",
                    "Para chorus 'normal' dejalo en 0. Sube si quieres caracter flanger.",
                    {}
                },
                {
                    "CHORUS_MIX", "Mix",
                    "Balance entre senial seca y procesada.",
                    "Mas senial con chorus. A 1.0 solo se oye la procesada.",
                    "Menos chorus. A 0 no se oye el efecto.",
                    "0.3-0.5 mantiene la presencia de la senial original. 1.0 para chorus dominante.",
                    {}
                }
            }
        },

        // ============= DELAY =============
        {
            "DELAY", "Delay",
            "Repite la senial con un retardo configurable. Con realimentacion crea una serie de echos cada vez mas atenuados. Ideal para rellenar espacio, generar ritmos secundarios o crear sensacion de profundidad.",
            {
                {
                    "DELAY_ON", "On/Off",
                    "Activa o desactiva el delay.",
                    "", "",
                    "Cuando esta apagado no consume CPU.",
                    {}
                },
                {
                    "DELAY_TIME", "Time",
                    "Tiempo entre cada repeticion, en milisegundos.",
                    "Echos mas espaciados.",
                    "Echos mas cercanos. A 50 ms se acerca a un slapback. A 1500 ms es un delay muy largo.",
                    "300-500 ms para delays ritmicos clasicos. Para slap-back rockabilly: 80-120 ms.",
                    {}
                },
                {
                    "DELAY_FB", "Feedback",
                    "Cuanto del echo vuelve a la entrada. Define cuantas repeticiones se oyen.",
                    "Mas echos audibles. A 0.95 se aproxima a una auto-oscilacion (el delay nunca se apaga).",
                    "Menos echos. A 0 solo se oye una repeticion.",
                    "0.3-0.5 para delays clasicos. 0.7+ para texturas ambientales evolucionantes.",
                    {}
                },
                {
                    "DELAY_MIX", "Mix",
                    "Balance entre la senial seca y el echo.",
                    "Mas presencia del echo. A 1.0 solo se oyen los echos.",
                    "Menos echo. A 0 no se oye.",
                    "0.2-0.4 para delay como acompanamiento. 0.6+ si quieres que el delay sea protagonista.",
                    {}
                }
            }
        },

        // ============= REVERB =============
        {
            "REVERB", "Reverb",
            "Simula la cola de un espacio acustico (habitacion, sala, catedral) anadiendo miles de reflexiones a la senial. Aporta sentido de espacio y profundidad. Indispensable para que el sonido no se sienta 'plano' o 'plastico'.",
            {
                {
                    "REVERB_ON", "On/Off",
                    "Activa o desactiva la reverb.",
                    "", "",
                    "Cuando esta apagada no consume CPU.",
                    {}
                },
                {
                    "REVERB_SIZE", "Size",
                    "Tamano percibido del espacio simulado.",
                    "Espacio mas grande. Cola mas larga, tipo iglesia o nave.",
                    "Espacio mas pequeno. Tipo cabina o habitacion pequena.",
                    "0.3 para habitacion. 0.5 para sala. 0.8+ para grandes espacios o efectos espaciales.",
                    {}
                },
                {
                    "REVERB_DAMP", "Damp",
                    "Amortiguacion de las frecuencias altas en la cola. Simula materiales absorbentes.",
                    "Cola mas oscura, mas absorbente. Suena a habitacion 'mullida'.",
                    "Cola mas brillante. Suena a espacio con superficies duras (azulejos, cristal).",
                    "0.5 da un equilibrio natural. Sube para pads suaves. Baja para reverb mas presente y brillante.",
                    {}
                },
                {
                    "REVERB_WIDTH", "Width",
                    "Ancho estereo de la cola de reverb.",
                    "Cola mas ancha en estereo. Sensacion de espacio inmersivo.",
                    "Cola mas centrada. Sonido mas mono.",
                    "1.0 para maxima inmersion estereo. Baja para mezclas que necesitan localizar el sonido al centro.",
                    {}
                },
                {
                    "REVERB_MIX", "Mix",
                    "Balance entre senial seca y reverberada.",
                    "Mas reverb. A 1.0 solo se oye la cola, sin senial directa.",
                    "Menos reverb. A 0 no se oye el efecto.",
                    "0.2-0.4 para reverb como ambiente sutil. 0.5+ para reverb prominente. 1.0 para sonidos completamente etereos.",
                    {}
                }
            }
        },

        // ============= MOD ENVELOPE =============
        {
            "MENV", "Mod Envelope",
            "El Mod Envelope es un segundo envelope ADSR independiente del envelope de amplitud. No afecta al volumen por defecto: se enruta a un destino especifico (cutoff, FM amount, pitch...) para que ese parametro siga una forma cuando tocas una nota. Es la pieza clave del sonido subtractivo clasico (el famoso 'filter envelope').",
            {
                {
                    "MENV_ATTACK", "Attack",
                    "Tiempo desde que pulsas la tecla hasta que el envelope llega a su maximo (definido por Depth).",
                    "Subida mas lenta del envelope. Para barridos progresivos.",
                    "Subida casi instantanea (0.001-0.01 s). Tipico de sonidos percusivos.",
                    "Filter envelope clasico: attack rapido. Pad swells: attack largo (0.5-2 s).",
                    {}
                },
                {
                    "MENV_DECAY", "Decay",
                    "Tiempo desde el pico hasta el nivel de Sustain.",
                    "Caida del envelope mas larga. Para barridos de filtro extendidos.",
                    "Caida muy rapida. Con Sustain=0 produce envolventes muy cortas (plucks).",
                    "Con Sustain=0, Decay define cuanto dura el efecto. Filter envelope tipico: 0.2-0.5 s.",
                    {}
                },
                {
                    "MENV_SUSTAIN", "Sustain",
                    "Nivel al que se queda el envelope mientras mantienes la tecla.",
                    "Efecto mas permanente. A 1 = el efecto se mantiene constante (filtro abierto todo el rato).",
                    "Efecto que decae a 0. Perfecto para plucks de filtro o pitch envelopes que se resuelven.",
                    "Para filter envelope clasico: Sustain a 0. Para 'filtro abierto y se queda asi': Sustain a 1.",
                    {}
                },
                {
                    "MENV_RELEASE", "Release",
                    "Tiempo que tarda en volver a 0 tras soltar la tecla.",
                    "Cola del envelope mas larga al soltar. El efecto se 'evapora'.",
                    "El efecto se corta en seco al soltar la tecla.",
                    "Suele ser similar al release del Amp Envelope para que el efecto coincida con la duracion de la nota.",
                    {}
                },
                {
                    "MENV_DEPTH", "Depth",
                    "Intensidad del envelope. Puede ser NEGATIVO (envelope invertido).",
                    "Mayor influencia sobre el destino. Con depth positivo + dest=Cutoff: el filtro se abre al inicio y se cierra.",
                    "Influencia inversa. Con depth NEGATIVO + dest=Pitch: el pitch empieza alto y cae (kick electronico clasico).",
                    "Depth + con Cutoff = filter envelope subtractivo. Depth - con Pitch = bombo de techno.",
                    {}
                },
                {
                    "MENV_DEST", "Destination",
                    "Que parametro modula el Mod Envelope. Mismos destinos que el LFO.",
                    "", "",
                    "Cutoff es el destino mas habitual (filter envelope). FM Amt con depth positivo crea FM bells. Pitch + depth negativo hace kicks.",
                    {
                        { "None",     "Desactivado." },
                        { "Pitch",    "Pitch envelope. Con depth - = kick electronico." },
                        { "Osc1 PW",  "Barrido del pulse width de OSC1 durante la nota." },
                        { "Osc2 PW",  "Barrido del pulse width de OSC2." },
                        { "Amp",      "Envelope adicional sobre el volumen. Suma al Amp Envelope." },
                        { "Mix",      "Cambia el balance OSC1/OSC2 a lo largo de la nota." },
                        { "FM Amt",   "Brillo FM que decae (el FM bell clasico, depth positivo)." },
                        { "Cutoff",   "Filter envelope: el destino mas usado. Filtro se abre al inicio y se cierra." },
                        { "Reso",     "Resonancia que cambia con la nota. Mas exotico." }
                    }
                }
            }
        }
    };
    return all;
}

const ComponentInfo* getComponentInfo(const juce::String& key)
{
    for (const auto& c : getAllComponents())
        if (c.key == key) return &c;
    return nullptr;
}

ParamLocation findParam(const juce::String& paramID)
{
    juce::String search = paramID;
    juce::String componentKey;

    if (paramID.startsWith("OSC1"))      { componentKey = "OSC";   search = paramID.substring(4); }
    else if (paramID.startsWith("OSC2")) { componentKey = "OSC";   search = paramID.substring(4); }
    else if (paramID.startsWith("LFO1")) { componentKey = "LFO";   search = paramID.substring(4); }
    else if (paramID.startsWith("LFO2")) { componentKey = "LFO";   search = paramID.substring(4); }
    else if (paramID.startsWith("MENV")) { componentKey = "MENV";  search = paramID; }
    else if (paramID == "OSC_MIX" || paramID == "OSC_MODE"
          || paramID == "FM_AMOUNT" || paramID == "SUB_WAVE" || paramID == "SUB_LEVEL")
    { componentKey = "MIXER"; search = paramID; }
    else if (paramID == "ATTACK" || paramID == "DECAY"
          || paramID == "SUSTAIN" || paramID == "RELEASE")
    { componentKey = "AMP_ENV"; search = paramID; }
    else if (paramID.startsWith("FILTER"))
    { componentKey = "FILTER"; search = paramID; }
    else if (paramID == "MASTER_GAIN" || paramID == "VEL_SENS" || paramID == "GLIDE"
          || paramID == "VOICE_MODE" || paramID.startsWith("UNISON"))
    { componentKey = "MASTER"; search = paramID; }
    else if (paramID.startsWith("CHORUS"))
    { componentKey = "CHORUS"; search = paramID; }
    else if (paramID.startsWith("DELAY"))
    { componentKey = "DELAY";  search = paramID; }
    else if (paramID.startsWith("REVERB"))
    { componentKey = "REVERB"; search = paramID; }

    if (componentKey.isEmpty()) return {};

    const auto* comp = getComponentInfo(componentKey);
    if (comp == nullptr) return {};

    for (int i = 0; i < (int) comp->sections.size(); ++i)
    {
        if (comp->sections[(size_t) i].paramID == search)
            return { componentKey, i };
    }

    return { componentKey, -1 };
}

} // namespace ParamInfoDatabase

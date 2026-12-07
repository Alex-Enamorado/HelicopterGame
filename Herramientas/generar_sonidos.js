// Genera los sonidos del juego (efectos y musica de 8 bits) como archivos WAV.
// Uso: node Herramientas/generar_sonidos.js   (se ejecuta una vez; los WAV quedan en Recursos/Sonidos)
// Todo se sintetiza aqui con ondas simples, asi que los sonidos son propios del proyecto.

const fs = require("fs");
const path = require("path");

const frecuenciaMuestreo = 22050;
const carpeta = path.join(__dirname, "..", "Recursos", "Sonidos");
fs.mkdirSync(carpeta, { recursive: true });

// Guarda un arreglo de muestras (-1 a 1) como WAV PCM de 16 bits, mono
function guardarWav(nombre, muestras) {
    const datos = Buffer.alloc(muestras.length * 2);
    for (let i = 0; i < muestras.length; i++) {
        let valor = Math.max(-1, Math.min(1, muestras[i]));
        datos.writeInt16LE(Math.round(valor * 32000), i * 2);
    }
    const cabecera = Buffer.alloc(44);
    cabecera.write("RIFF", 0);
    cabecera.writeUInt32LE(36 + datos.length, 4);
    cabecera.write("WAVE", 8);
    cabecera.write("fmt ", 12);
    cabecera.writeUInt32LE(16, 16);
    cabecera.writeUInt16LE(1, 20);                       // PCM
    cabecera.writeUInt16LE(1, 22);                       // mono
    cabecera.writeUInt32LE(frecuenciaMuestreo, 24);
    cabecera.writeUInt32LE(frecuenciaMuestreo * 2, 28);  // bytes por segundo
    cabecera.writeUInt16LE(2, 32);
    cabecera.writeUInt16LE(16, 34);
    cabecera.write("data", 36);
    cabecera.writeUInt32LE(datos.length, 40);
    fs.writeFileSync(path.join(carpeta, nombre + ".wav"), Buffer.concat([cabecera, datos]));
    console.log(nombre + ".wav  " + (muestras.length / frecuenciaMuestreo).toFixed(2) + " s");
}

// Generador de ruido con semilla fija, para que los archivos salgan iguales cada vez
let semilla = 12345;
function ruido() {
    semilla = (semilla * 1103515245 + 12345) % 2147483648;
    return (semilla / 2147483648) * 2 - 1;
}

function cuadrada(fase, ciclo) { return (fase % 1) < ciclo ? 1 : -1; }
function triangular(fase) { const f = fase % 1; return f < 0.5 ? 4 * f - 1 : 3 - 4 * f; }

// Crea un sonido de "segundos" de duracion; funcion(t, i) devuelve la muestra en el tiempo t
function crear(segundos, funcion) {
    const cantidad = Math.round(segundos * frecuenciaMuestreo);
    const muestras = new Array(cantidad);
    for (let i = 0; i < cantidad; i++) { muestras[i] = funcion(i / frecuenciaMuestreo, i); }
    // Entrada y salida muy cortas para que no suene un "clic"
    const borde = Math.min(110, Math.floor(cantidad / 4));
    for (let i = 0; i < borde; i++) {
        muestras[i] *= i / borde;
        muestras[cantidad - 1 - i] *= i / borde;
    }
    return muestras;
}

// Una nota con barrido de frecuencia, usando la fase acumulada
function barrido(segundos, desde, hasta, forma, volumen) {
    let fase = 0;
    return crear(segundos, (t) => {
        const avance = t / segundos;
        const frecuencia = desde + (hasta - desde) * avance;
        fase += frecuencia / frecuenciaMuestreo;
        return forma(fase) * volumen * (1 - avance * 0.7);
    });
}

function concatenar(lista) { return [].concat(...lista); }

function nota(frecuencia, segundos, forma, volumen) {
    let fase = 0;
    return crear(segundos, (t) => {
        fase += frecuencia / frecuenciaMuestreo;
        const caida = Math.exp(-3 * t / segundos);
        return forma(fase) * volumen * caida;
    });
}

const cuadrada50 = (f) => cuadrada(f, 0.5);
const cuadrada25 = (f) => cuadrada(f, 0.25);

// --- Efectos ---
guardarWav("disparo", barrido(0.09, 900, 300, cuadrada25, 0.45));

let filtro = 0;
guardarWav("explosion", crear(0.7, (t) => {
    // Ruido filtrado (se oye grave) que se apaga, mas un golpe grave
    filtro += (ruido() - filtro) * 0.12;
    const caida = Math.exp(-4.5 * t);
    return (filtro * 2.2 + Math.sin(2 * Math.PI * 55 * t) * 0.5) * caida * 0.8;
}));

let filtroGolpe = 0;
guardarWav("golpe", crear(0.25, (t) => {
    filtroGolpe += (ruido() - filtroGolpe) * 0.3;
    const caida = Math.exp(-12 * t);
    return (filtroGolpe * 0.9 + cuadrada(120 * t, 0.5) * 0.4) * caida;
}));

guardarWav("rescate", concatenar([nota(1047, 0.07, cuadrada25, 0.35), nota(1319, 0.07, cuadrada25, 0.35),
                                  nota(1568, 0.12, cuadrada25, 0.35)]));

guardarWav("repostaje", barrido(0.35, 300, 900, triangular, 0.55));

guardarWav("alarma", concatenar([nota(880, 0.12, cuadrada50, 0.3), nota(660, 0.12, cuadrada50, 0.3),
                                 nota(880, 0.12, cuadrada50, 0.3), nota(660, 0.12, cuadrada50, 0.3)]));

guardarWav("victoria", concatenar([nota(784, 0.12, cuadrada25, 0.35), nota(1047, 0.12, cuadrada25, 0.35),
                                   nota(1319, 0.12, cuadrada25, 0.35), nota(1568, 0.35, cuadrada25, 0.35)]));

guardarWav("derrota", concatenar([nota(784, 0.18, triangular, 0.5), nota(659, 0.18, triangular, 0.5),
                                  nota(523, 0.18, triangular, 0.5), nota(392, 0.45, triangular, 0.5)]));

// Caja de balas: un chasquido que sube y un tono corto (no usa ruido, asi la musica no cambia)
guardarWav("recarga", concatenar([barrido(0.06, 200, 500, cuadrada50, 0.35), nota(880, 0.1, cuadrada25, 0.3)]));

// Moneda: dos notas agudas seguidas
guardarWav("moneda", concatenar([nota(988, 0.06, cuadrada25, 0.3), nota(1319, 0.2, cuadrada25, 0.3)]));

// --- Musica: 8 compases a 120 pulsos por minuto (16 s), se repite sin fin en el juego ---
const segundosPorPulso = 0.5;
const compases = 8;
const duracion = compases * 4 * segundosPorPulso;
// Progresion La menor - Fa - Do - Sol (un compas cada una, dos vueltas)
const bajos = [110, 87.31, 130.81, 98];
// Melodia en corcheas (0 = silencio), escala pentatonica de La menor
const melodia = [
    440, 0, 523, 587, 659, 0, 587, 523,     440, 0, 440, 523, 587, 0, 523, 440,
    392, 0, 440, 523, 587, 0, 659, 587,     523, 0, 494, 440, 392, 0, 0, 0,
    659, 0, 784, 659, 587, 0, 523, 587,     659, 0, 587, 523, 440, 0, 0, 0,
    523, 0, 587, 659, 784, 0, 659, 587,     523, 0, 494, 523, 440, 0, 0, 0,
];
let faseBajo = 0;
let faseMelodia = 0;
const musica = crear(duracion, (t) => {
    const pulso = t / segundosPorPulso;
    const compas = Math.floor(pulso / 4) % bajos.length;
    const corchea = Math.floor(pulso * 2);
    const posicionEnCorchea = (pulso * 2) % 1;

    // Bajo triangular que marca cada corchea
    faseBajo += bajos[compas] / frecuenciaMuestreo;
    const bajo = triangular(faseBajo) * 0.35 * (1 - posicionEnCorchea * 0.5);

    // Melodia cuadrada con una caida en cada nota
    const frecuencia = melodia[corchea % melodia.length];
    let voz = 0;
    if (frecuencia > 0) {
        faseMelodia += frecuencia / frecuenciaMuestreo;
        voz = cuadrada(faseMelodia, 0.25) * 0.16 * Math.exp(-3 * posicionEnCorchea);
    }

    // Platillo suave en el contratiempo
    const enContratiempo = Math.floor(pulso * 2) % 2 === 1;
    const platillo = enContratiempo ? ruido() * 0.05 * Math.exp(-25 * (posicionEnCorchea * 0.25)) : 0;

    return bajo + voz + platillo;
});
guardarWav("musica", musica);

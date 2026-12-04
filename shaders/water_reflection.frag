precision mediump float;

varying vec2 v_uv;
uniform float u_time;
uniform sampler2D u_normalMap;

vec4 getCover(vec2 uv, float t) {
    // Añadimos 't' (tiempo) para que los colores de fondo también fluyan
    vec3 col;
    col.r = 0.5 + 0.5 * sin(uv.x * 8.0 + t * 0.5);
    col.g = 0.5 + 0.5 * cos(uv.y * 6.0 - t * 0.4);
    col.b = 0.5 + 0.5 * sin((uv.x + uv.y) * 5.0 + t * 0.6);
    return vec4(col, 1.0);
}

void main() {
    // 1. VELOCIDAD Y ESCALA: 
    // Antes multiplicábamos por 2.0 y sumábamos 0.05. 
    // Ahora multiplicamos por 3.0 (ondas más pequeñas) y sumamos más rápido.
    vec2 uv1 = v_uv * 3.5 + vec2(u_time * 0.20, u_time * 0.15);
    vec2 uv2 = v_uv * 2.8 - vec2(u_time * 0.18, u_time * 0.25);

    vec3 n1 = texture2D(u_normalMap, uv1).rgb;
    vec3 n2 = texture2D(u_normalMap, uv2).rgb;
    vec3 normal = (n1 + n2) * 0.5;

    // 2. INTENSIDAD DE LA DISTORSIÓN:
    // Antes era 0.06, ahora es 0.15 para que rompa más la imagen.
    vec2 distortion = (normal.xy - 0.5) * 0.15;

    // Aplicamos la distorsión y pasamos el tiempo a getCover
    vec4 cover = getCover(v_uv + distortion, u_time);
    vec4 waterTint = vec4(0.1, 0.35, 0.6, 1.0);

    gl_FragColor = mix(waterTint, cover, 0.75);
}

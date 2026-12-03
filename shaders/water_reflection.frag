precision mediump float;

varying vec2 v_uv;
uniform float u_time;
uniform sampler2D u_normalMap;

vec4 getCover(vec2 uv) {
    // Patrón procedural tipo "portada" para visualizar la distorsión
    vec3 col;
    col.r = 0.5 + 0.5 * sin(uv.x * 8.0);
    col.g = 0.5 + 0.5 * cos(uv.y * 6.0);
    col.b = 0.5 + 0.5 * sin((uv.x + uv.y) * 5.0);
    return vec4(col, 1.0);
}

void main() {
    // Dos capas de normal map desplazándose en direcciones distintas
    vec2 uv1 = v_uv * 2.0 + vec2(u_time * 0.05, u_time * 0.03);
    vec2 uv2 = v_uv * 1.7 - vec2(u_time * 0.04, u_time * 0.06);

    vec3 n1 = texture2D(u_normalMap, uv1).rgb;
    vec3 n2 = texture2D(u_normalMap, uv2).rgb;
    vec3 normal = (n1 + n2) * 0.5;

    // Distorsión en coordenadas UV
    vec2 distortion = (normal.xy - 0.5) * 0.06;

    // "Portada" reflejada y distorsionada por el agua
    vec4 cover = getCover(v_uv + distortion);
    vec4 waterTint = vec4(0.1, 0.35, 0.6, 1.0);

    gl_FragColor = mix(waterTint, cover, 0.75);
}

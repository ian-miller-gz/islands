struct Element {
  Position : vec2<f32>,
  Extent : vec2<f32>,
  Frame : vec4<f32>,
  Color : vec4<f32>,
  Axis : vec2<f32>,
  Fringe : f32,
  Caps : f32,
  Near : f32,
  Far : f32,
  Padding : vec2<f32>,
}

struct S {
  tint_symbol : array<Element>,
}

@group(0u) @binding(0u) var<storage, read> elements : S;

struct S_1 {
  ViewProjectionMatrix : mat4x4<f32>,
}

@group(1u) @binding(0u) var<uniform> Uniform : S_1;

var<private> v : vec2<f32>;

var<private> v_1 : vec4<f32>;

var<private> v_2 : vec3<f32>;

var<private> v_3 : vec2<f32>;

var<private> v_4 : vec4<f32>;

var<private> v_5 : vec4<f32>;

fn main_inner(v_6 : u32) {
  var VERTEX_POSITION : array<vec2<f32>, 4u>;
  var TRIANGLE_INDICES : array<u32, 6u>;
  TRIANGLE_INDICES = array<u32, 6u>(0u, 1u, 2u, 3u, 2u, 1u);
  VERTEX_POSITION = array<vec2<f32>, 4u>(vec2<f32>(), vec2<f32>(1.0f, 0.0f), vec2<f32>(0.0f, 1.0f), vec2<f32>(1.0f));
  let v_7 = TRIANGLE_INDICES[(v_6 % 6u)];
  let v_8 = elements.tint_symbol[(v_6 / 6u)];
  let v_9 = v_8.Extent;
  let v_10 = v_8.Frame;
  let v_11 = v_8.Axis;
  let v_12 = v_8.Fringe;
  let v_13 = VERTEX_POSITION[v_7];
  let v_14 = (v_12 * 0.5f);
  let v_15 = u32(v_8.Caps);
  let v_16 = select(0.0f, v_14, ((v_15 & 1u) != 0u));
  let v_17 = select(0.0f, v_14, ((v_15 & 2u) != 0u));
  let v_18 = v_13.x;
  let v_19 = v_9.x;
  let v_20 = v_9.y;
  let v_21 = ((v_13.y * (v_20 + v_12)) - v_14);
  let v_22 = (v_20 * 0.5f);
  let v_23 = (v_21 - v_22);
  let v_24 = (((v_18 * ((v_19 + v_16) + v_17)) - v_16) + (v_23 * mix(-(v_8.Near), v_8.Far, v_18)));
  let v_25 = ((v_8.Position + (v_11 * v_24)) + (vec2<f32>(-(v_11.y), v_11.x) * v_21));
  let v_26 = (vec4<f32>(v_25.x, v_25.y, 0.0f, 1.0f) * transpose(Uniform.ViewProjectionMatrix));
  let v_27 = select(65536.0f, v_24, (v_16 > 0.0f));
  var v_28 : f32;
  if ((v_17 > 0.0f)) {
    v_28 = (v_19 - v_24);
  } else {
    v_28 = 65536.0f;
  }
  let v_29 = vec2<f32>(v_27, v_28);
  let v_30 = (v_9 * 0.5f);
  var v_31 : vec4<f32>;
  if (((v_15 & 4u) != 0u)) {
    let v_32 = v_30.x;
    let v_33 = v_30.y;
    v_31 = vec4<f32>((v_24 - v_32), (v_21 - v_33), v_32, v_33);
  } else {
    v_31 = vec4<f32>();
  }
  let v_34 = v_31;
  v = (v_10.xy + (v_13 * v_10.zw));
  v_1 = v_8.Color;
  v_2 = vec3<f32>(v_23, v_22, v_12);
  v_3 = v_29;
  v_4 = v_34;
  v_5 = v_26;
}

struct tint_symbol_2 {
  @location(0u)
  m : vec2<f32>,
  @location(1u)
  m_1 : vec4<f32>,
  @location(2u)
  m_2 : vec3<f32>,
  @location(3u)
  m_3 : vec2<f32>,
  @location(4u)
  m_4 : vec4<f32>,
  @builtin(position)
  tint_symbol_1 : vec4<f32>,
}

@vertex
fn main(@builtin(vertex_index) v_35 : u32) -> tint_symbol_2 {
  main_inner(v_35);
  return tint_symbol_2(v, v_1, v_2, v_3, v_4, v_5);
}

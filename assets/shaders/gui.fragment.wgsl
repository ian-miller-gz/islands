@group(2u) @binding(0u) var Texture : texture_2d<f32>;

@group(2u) @binding(1u) var Sampler : sampler;

var<private> v : vec4<f32>;

fn main_inner(v_1 : vec2<f32>, v_2 : vec4<f32>, v_3 : vec3<f32>, v_4 : vec2<f32>, v_5 : vec4<f32>) {
  let v_6 = (v_2 * textureSample(Texture, Sampler, v_1));
  let v_7 = v_5.z;
  var v_8 : vec4<f32>;
  if ((v_7 > 0.0f)) {
    var v_9 : vec4<f32> = v_6;
    v_9.w = (v_6.w * clamp((((min(v_7, v_5.w) - length(v_5.xy)) / v_3.z) + 0.5f), 0.0f, 1.0f));
    v_8 = v_9;
  } else {
    let v_10 = v_3.z;
    var v_11 : vec4<f32>;
    if ((v_10 > 0.0f)) {
      var v_12 : vec4<f32> = v_6;
      v_12.w = (v_6.w * clamp(((min((v_3.y - abs(v_3.x)), min(v_4.x, v_4.y)) / v_10) + 0.5f), 0.0f, 1.0f));
      v_11 = v_12;
    } else {
      v_11 = v_6;
    }
    v_8 = v_11;
  }
  v = v_8;
}

@fragment
fn main(@location(0u) v_13 : vec2<f32>, @location(1u) v_14 : vec4<f32>, @location(2u) v_15 : vec3<f32>, @location(3u) v_16 : vec2<f32>, @location(4u) v_17 : vec4<f32>) -> @location(0u) vec4<f32> {
  main_inner(v_13, v_14, v_15, v_16, v_17);
  return v;
}

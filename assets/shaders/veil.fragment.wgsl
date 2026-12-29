var<private> v : vec4<f32>;

fn main_inner() {
  v = vec4<f32>(0.0f, 0.0f, 0.0f, 1.0f);
}

@fragment
fn main() -> @location(0u) vec4<f32> {
  main_inner();
  return v;
}

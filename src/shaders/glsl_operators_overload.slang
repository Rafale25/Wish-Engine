float4 operator*(float4x4 a, float4 b) {
    return mul(a, b);
}

// Not possible anymore because newer slang version multiplies element by element when both types are the same
// float4x4 operator*(float4x4 a, float4x4 b) {
//     return mul(a, b);
// }

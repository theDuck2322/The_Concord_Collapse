#version 450 core

in vec3 FragPos;
in vec3 Normal;
in vec2 TexCoord;
in vec4 VertexColor;

uniform vec3 lightPos;
uniform vec3 lightColor;
uniform vec3 viewPos;

uniform sampler2D diffuseMap;
uniform int hasDiffuseMap;
uniform int useVertexColors;
uniform vec3 materialDefaultColor;

out vec4 FragColor;

void main()
{
    vec3 albedo = materialDefaultColor;
    
    if (hasDiffuseMap == 1)
    {
        albedo = texture(diffuseMap, TexCoord).rgb;
    }
    else if (useVertexColors == 1)
    {
        albedo = VertexColor.rgb;
    }
    
    vec3 normal = normalize(Normal);
    vec3 lightDir = normalize(lightPos - FragPos);
    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDir, normal);
    
    // Ambient
    float ambientStrength = 0.3;
    vec3 ambient = ambientStrength * albedo;
    
    // Diffuse
    float diff = max(dot(normal, lightDir), 0.0);
    vec3 diffuse = diff * lightColor * albedo;
    
    // Specular
    float specStrength = 0.5;
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    vec3 specular = specStrength * spec * lightColor;
    
    vec3 result = ambient + diffuse + specular;
    
    // Gamma correction
    result = pow(result, vec3(1.0/2.2));
    
    FragColor = vec4(result, 1.0);
}
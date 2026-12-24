# Auto Deco AI & Templates Mod

Mod de personalizacion y decoracion automatica de vehiculos mediante inteligencia artificial generativa y catalogo de plantillas dinamicas.

## Caracteristicas
- **Decoracion por IA**: Escribe un prompt y la IA generara la pintura, vinilos y accesorios.
- **Plantillas Preestablecidas (Presets)**: Colecciones listas para aplicar: Racing, Cyberpunk, Classic Rally, JDM, Stealth.
- **Mapeo Dinamico**: Adaptacion inteligente de texturas a cualquier carroceria del juego.
- **Soporte de Accesorios**: Spoilers, rines, luces de neon inferiores (underglow) y kits de carroceria vinculados.

## Instalacion
1. Descarga el archivo compilado `AutoDecoAIMod.dll` (Windows) o `AutoDecoAIMod.so` (Linux).
2. Colocalo en la carpeta `mods/` de tu juego o simulador.
3. Asegurate de incluir el archivo `mod.json` en la misma carpeta para que se carguen las plantillas.

## Comandos de Consola / Uso en Juego
- `/autodeco template <id_plantilla>` - Aplica una plantilla inmediata (`tpl_pro_racing`, `tpl_cyberpunk_neon`).
- `/autodeco ai "<tu prompt descriptivo>"` - Genera una decoracion automatica con IA basada en texto.
- `/autodeco list` - Muestra todas las plantillas disponibles.
- `/autodeco reset` - Vuelve el auto a su apariencia de fabrica.

## Requisitos
- API del Juego compatible con carga de texturas en runtime.
- Conexion a internet activa (solo para generacion avanzada por IA).

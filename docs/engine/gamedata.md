# Diagnóstico de gamedata

Las entradas de L4D2 están en [sourcetvmanager.games.txt](../../addons/sourcemod/gamedata/sourcetvmanager.games.txt).
La consola identifica sección, clave, plataforma y biblioteca cuando se intenta
usar una dependencia que no resuelve. El registro de errores de SourceMod
conserva el mismo aviso una vez por clave y carga.

| Entrada | Sección | Módulo | Función afectada |
| --- | --- | --- | --- |
| `CHLTVDemoRecorder::StartRecording` y `CHLTVDemoRecorder::StopRecording` | Signatures, Linux | engine | Hooks que notifican inicio y cierre. Si falla uno, la grabación gestionada queda indisponible. |
| `CHLTVServer::BroadcastEventLocal` | Signatures | engine | Envío de eventos a espectadores locales. |
| `CHLTVServer::BroadcastLocalChat` | Signatures | engine | Forwards de chat de espectadores. |
| `CHLTVServer::Shutdown` | Signatures y Offsets | engine | La firma sirve de base para extraer el desplazamiento del grabador. El slot se usa al cerrar la instancia. |
| `host_client` | Signatures y Addresses | engine | Contexto para ejecutar comandos del bot SourceTV. |
| `CHLTVServer::m_DemoRecorder` y `CHLTVDemoRecorder_BaseOffset` | Addresses y Offsets | engine | Identificación del grabador de cada instancia. |
| `IServer_from_CHLTVServer` | Offsets | engine | Ajuste del receptor para eventos locales y forwards de chat. |
| `CHLTVServer::ConnectClient`, `RejectConnection` y `GetChallengeType`. `CBaseClient::ActivatePlayer` y `Disconnect` (Linux) | Offsets | engine | Conexión, desafío y ciclo de vida de espectadores. |
| `CGameClient::ClientPrintf` (Linux), `CBaseClient::m_NetChannel` y `CNetChan::SendNetMsg` | Offsets | engine | Redirección de la consola y salida de comandos del bot SourceTV. |
| `CBaseServer::BroadcastPrintf` y `CBaseClient::FireGameEvent` | Offsets | engine | Impresión para espectadores y envío de eventos a clientes. |
| `CHLTVDirector::m_iPVSEntity`, `m_vPVSOrigin` y `m_nNextShotTick` | Offsets | server | Selección de entidad, origen y próximo tick de cámara. |

La resolución de estas entradas se realiza en los puntos que las consumen. Por
ejemplo, el fallo de `BroadcastEventLocal` aparece al intentar enviar un evento
local. Un símbolo encontrado solo comprueba el selector. El funcionamiento del
grabador y del cierre de demos se comprueba con el [escenario en SRCDS](../testing/README.md).

En SRCDS Linux x86 build `10097`, se verificaron los seis símbolos del motor.
Con un selector incorrecto de `CHLTVDemoRecorder::StartRecording`, la consola
identificó la firma y el grabador gestionado quedó indisponible. La extensión
siguió cargada y volvió a iniciar con el gamedata original.

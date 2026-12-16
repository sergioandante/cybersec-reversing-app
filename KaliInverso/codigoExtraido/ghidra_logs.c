
char * logs(undefined4 param_1)

{
  switch(param_1) {
  case 0:
    return "OK";
  case 1:
    return "argumento invalido";
  default:
    return "estado desconocido";
  case 10:
    return "usuario incorrecto";
  case 0xb:
    return "clave incorrecta";
  case 0xc:
    return "cuenta bloqueada";
  case 0x14:
    return "peso fuera de rango";
  case 0x15:
    return "distancia fuera de rango";
  case 0x16:
    return "categoria invalida";
  case 0x1e:
    return "no se pudo abrir el archivo";
  case 0x1f:
    return "error de lectura";
  case 0x20:
    return "error de escritura";
  }
}


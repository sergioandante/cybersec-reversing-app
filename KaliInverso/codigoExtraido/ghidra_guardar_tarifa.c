
long guardar_tarifa(char *param_1,long param_2,undefined4 *param_3,undefined8 *param_4)

{
  int iVar1;
  FILE *__stream;
  char *pcVar2;
  long lVar3;
  
  if (param_1 == (char *)0x0) {
    return 1;
  }
  if (param_2 == 0) {
    lVar3 = 1;
  }
  else if ((param_3 == (undefined4 *)0x0) || (param_4 == (undefined8 *)0x0)) {
    lVar3 = 1;
  }
  else {
    __stream = fopen(param_1,"w");
    if (__stream == (FILE *)0x0) {
      lVar3 = 0x1e;
    }
    else {
      pcVar2 = "EXPRESS";
      if (param_3[2] != 1) {
        pcVar2 = "ESTANDAR";
      }
      iVar1 = __fprintf_chk(__stream,1,
                            "REPORTE DE TARIFA\nusuario=%s\npeso_g=%u\ndistancia_km=%u\ncategoria=%s\nbase_peso_c=%lld\ncosto_dist_c=%lld\nrecargo_c=%lld\ndescuento_c=%lld\ntotal_c=%lld\n"
                            ,param_2,*param_3,param_3[1],pcVar2,*param_4,param_4[1],param_4[2],
                            param_4[3],param_4[4]);
      if (iVar1 < 0) {
        fclose(__stream);
        lVar3 = 0x20;
      }
      else {
        iVar1 = fclose(__stream);
        lVar3 = (ulong)(iVar1 != 0) << 5;
      }
    }
  }
  return lVar3;
}



undefined8 leer_reporte(char *param_1,void *param_2,ulong param_3)

{
  int iVar1;
  FILE *__stream;
  size_t sVar2;
  undefined8 uVar3;
  
  if ((param_2 == (void *)0x0 || param_3 < 2) || (param_1 == (char *)0x0)) {
    uVar3 = 1;
  }
  else {
    __stream = fopen(param_1,"r");
    if (__stream == (FILE *)0x0) {
      uVar3 = 0x1e;
    }
    else {
      sVar2 = fread(param_2,1,param_3 - 1,__stream);
      iVar1 = ferror(__stream);
      if (iVar1 == 0) {
        *(undefined1 *)((long)param_2 + sVar2) = 0;
        fclose(__stream);
        uVar3 = 0;
      }
      else {
        fclose(__stream);
        uVar3 = 0x1f;
      }
    }
  }
  return uVar3;
}


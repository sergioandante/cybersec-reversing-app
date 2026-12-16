
undefined8 auth_login(char *param_1,char *usuario_ingresado,char *contrasena_ingresada)

{
  int iVar1;
  int iVar2;
  undefined8 uVar3;
  
  if ((usuario_ingresado == (char *)0x0 || contrasena_ingresada == (char *)0x0) ||
     (param_1 == (char *)0x0)) {
    uVar3 = 1;
  }
  else {
    iVar1 = *(int *)(param_1 + 0x20);
    uVar3 = 0xc;
    if (iVar1 < 3) {
      iVar2 = strcmp(usuario_ingresado,"admin");
      if (iVar2 == 0) {
        iVar2 = strcmp(contrasena_ingresada,"Cyber2026!");
        if (iVar2 == 0) {
          strncpy(param_1,usuario_ingresado,0x1f);
          param_1[0x24] = '\x01';
          param_1[0x25] = '\0';
          param_1[0x26] = '\0';
          param_1[0x27] = '\0';
          uVar3 = 0;
        }
        else {
          *(int *)(param_1 + 0x20) = iVar1 + 1;
          uVar3 = 0xb;
        }
      }
      else {
        *(int *)(param_1 + 0x20) = iVar1 + 1;
        uVar3 = 10;
      }
    }
  }
  return uVar3;
}


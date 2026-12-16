
undefined8 Leer_entrada(undefined8 param_1,char *param_2,int param_3)

{
  char *pcVar1;
  size_t sVar2;
  undefined8 uVar3;
  
  __printf_chk(1,&DAT_001021b9,param_1);
  fflush(stdout);
  pcVar1 = fgets(param_2,param_3,stdin);
  if (pcVar1 == (char *)0x0) {
    uVar3 = 0xffffffff;
  }
  else {
    sVar2 = strcspn(param_2,"\r\n");
    param_2[sVar2] = '\0';
    uVar3 = 0;
  }
  return uVar3;
}


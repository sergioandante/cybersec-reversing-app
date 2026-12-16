
undefined8 calcular_tarifas(uint *param_1,long *param_2)

{
  uint uVar1;
  undefined8 uVar2;
  long lVar3;
  long lVar4;
  
  if ((param_1 == (uint *)0x0) || (param_2 == (long *)0x0)) {
    uVar2 = 1;
  }
  else {
    uVar1 = *param_1;
    uVar2 = 0x14;
    if (((uVar1 - 1 < 50000) && (uVar2 = 0x15, param_1[1] - 1 < 3000)) &&
       (uVar2 = 0x16, param_1[2] < 2)) {
      if (uVar1 < 0x3e9) {
        *param_2 = 500;
      }
      else {
        *param_2 = (-(ulong)(uVar1 < 0x1389) & 0xfffffffffffff8f8) + 3000;
      }
      uVar1 = param_1[1];
      param_2[1] = (ulong)uVar1 * 10;
      lVar3 = (ulong)uVar1 * 10 + *param_2;
      lVar4 = 0;
      if (param_1[2] == 1) {
        lVar4 = lVar3 + 3;
        if (-1 < lVar3) {
          lVar4 = lVar3;
        }
        lVar4 = lVar4 >> 2;
      }
      param_2[2] = lVar4;
      lVar4 = lVar4 + lVar3;
      lVar3 = 0;
      if (19999 < lVar4) {
        lVar3 = lVar4 / 10;
      }
      param_2[3] = lVar3;
      param_2[4] = lVar4 - lVar3;
      return 0;
    }
  }
  return uVar2;
}


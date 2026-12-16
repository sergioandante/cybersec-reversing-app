
undefined4 UndefinedFunction_00101793(void)

{
  bool bVar1;
  int iVar2;
  int iVar3;
  undefined8 uVar4;
  long lVar5;
  byte *pbVar6;
  byte *pbVar7;
  long in_FS_OFFSET;
  bool bVar8;
  bool bVar9;
  bool bVar10;
  byte bVar11;
  undefined4 uStack_50c;
  undefined1 auStack_500 [12];
  undefined4 uStack_4f4;
  undefined4 uStack_4f0;
  undefined4 uStack_4ec;
  undefined8 uStack_4e8;
  undefined8 uStack_4e0;
  undefined8 uStack_4d8;
  undefined8 uStack_4d0;
  undefined8 uStack_4c8;
  undefined1 auStack_4b8 [32];
  int iStack_498;
  byte abStack_488 [64];
  undefined1 auStack_448 [1032];
  long lStack_40;
  
  bVar11 = 0;
  lStack_40 = *(long *)(in_FS_OFFSET + 0x28);
  iVar2 = FUN_0010149a("logs/bitacora.log");
  if (iVar2 != 0) {
    __fprintf_chk(stderr,1,"[WARN] bitacora no disponible\n");
  }
  FUN_001014ce(0,&DAT_001021d8,0,"inicio");
  FUN_001015d6(auStack_4b8);
  do {
    iVar2 = Leer_entrada("Usuario: ",abStack_488,0x40);
    if (iVar2 != 0) goto LAB_001018f3;
    iVar2 = Leer_entrada("Clave: ",auStack_448,0x40);
    if (iVar2 != 0) goto LAB_001018f3;
    iVar3 = auth_login(auStack_4b8,abStack_488,auStack_448);
    iVar2 = iStack_498;
    if (iVar3 == 0) {
      __printf_chk(1,"[OK] Acceso concedido.\n");
      FUN_001014ce(0,&DAT_00102216,0,"login correcto");
      uStack_50c = 0;
      bVar1 = false;
      goto LAB_00101c15;
    }
    uVar4 = logs(iVar3);
    __printf_chk(1,"[ERROR] %s (intento %d/%d)\n",uVar4,iVar2,3);
    FUN_001014ce(1,&DAT_00102216,iVar3,"login fallido");
  } while (iStack_498 < 3);
  uVar4 = logs(0xc);
  __printf_chk(1,"[BLOQUEADO] %s\n",uVar4);
  FUN_001014ce(2,&DAT_00102216,0xc,"cuenta bloqueada");
LAB_001018f3:
  FUN_001015ac();
  uStack_50c = 2;
  goto LAB_00101d41;
LAB_00101c15:
  __printf_chk(1,"\n1) Calcular tarifa  2) Guardar reporte  3) Leer reporte  0) Salir\n");
  iVar2 = Leer_entrada(&DAT_00102255,abStack_488,0x10);
  bVar8 = false;
  if (iVar2 == 0) {
    lVar5 = 2;
    bVar10 = true;
    pbVar6 = abStack_488;
    pbVar7 = &DAT_00102258;
    do {
      if (lVar5 == 0) break;
      lVar5 = lVar5 + -1;
      bVar8 = *pbVar6 < *pbVar7;
      bVar10 = *pbVar6 == *pbVar7;
      pbVar6 = pbVar6 + (ulong)bVar11 * -2 + 1;
      pbVar7 = pbVar7 + (ulong)bVar11 * -2 + 1;
    } while (bVar10);
    bVar9 = false;
    if ((!bVar8 && !bVar10) == bVar8) goto LAB_00101d1f;
    lVar5 = 2;
    bVar8 = false;
    pbVar6 = abStack_488;
    pbVar7 = &DAT_0010225a;
    do {
      if (lVar5 == 0) break;
      lVar5 = lVar5 + -1;
      bVar9 = *pbVar6 < *pbVar7;
      bVar8 = *pbVar6 == *pbVar7;
      pbVar6 = pbVar6 + (ulong)bVar11 * -2 + 1;
      pbVar7 = pbVar7 + (ulong)bVar11 * -2 + 1;
    } while (bVar8);
    bVar10 = false;
    if ((!bVar9 && !bVar8) == bVar9) {
      iVar2 = FUN_0010171c("Peso (g): ",auStack_500);
      if (iVar2 == 0) {
        uStack_4f4 = auStack_500._0_4_;
        iVar2 = FUN_0010171c("Distancia (km): ",auStack_500);
        if (iVar2 == 0) {
          uStack_4f0 = auStack_500._0_4_;
          iVar2 = FUN_0010171c("Categoria (0=estandar, 1=express): ",auStack_500);
          if (iVar2 == 0) {
            uStack_4ec = auStack_500._0_4_;
            iVar2 = calcular_tarifas(&uStack_4f4,&uStack_4e8);
            if (iVar2 == 0) {
              __printf_chk(1,
                           "  Base por peso : %lld c\n  Costo distancia: %lld c\n  Recargo       : %lld c\n  Descuento     : %lld c\n  TOTAL         : %lld c\n"
                           ,uStack_4e8,uStack_4e0,uStack_4d8,uStack_4d0,uStack_4c8);
              FUN_001014ce(0,"tarifas",0,"calculo correcto");
              bVar1 = true;
            }
            else {
              uVar4 = logs(iVar2);
              __printf_chk(1,"[ERROR] %s\n",uVar4);
              FUN_001014ce(1,"tarifas",iVar2,"calculo rechazado");
              bVar1 = false;
            }
          }
          else {
            __printf_chk(1,"[ERROR] entrada invalida\n");
          }
        }
        else {
          __printf_chk(1,"[ERROR] entrada invalida\n");
        }
      }
      else {
        __printf_chk(1,"[ERROR] entrada invalida\n");
      }
    }
    else {
      lVar5 = 2;
      bVar8 = false;
      pbVar6 = abStack_488;
      pbVar7 = &DAT_001022c9;
      do {
        if (lVar5 == 0) break;
        lVar5 = lVar5 + -1;
        bVar10 = *pbVar6 < *pbVar7;
        bVar8 = *pbVar6 == *pbVar7;
        pbVar6 = pbVar6 + (ulong)bVar11 * -2 + 1;
        pbVar7 = pbVar7 + (ulong)bVar11 * -2 + 1;
      } while (bVar8);
      bVar9 = false;
      bVar8 = (!bVar10 && !bVar8) == bVar10;
      if (bVar8) {
        if (bVar1) {
          iVar2 = guardar_tarifa("data/reporte.txt",auStack_4b8,&uStack_4f4,&uStack_4e8);
          if (iVar2 == 0) {
            __printf_chk(1,"[OK] Reporte guardado en %s\n","data/reporte.txt");
            FUN_001014ce(0,"storage",0,"reporte guardado");
          }
          else {
            uVar4 = logs(iVar2);
            __printf_chk(1,"[ERROR] %s\n",uVar4);
            FUN_001014ce(2,"storage",iVar2,"guardar reporte");
            uStack_50c = 3;
          }
        }
        else {
          __printf_chk(1,"[ERROR] no hay calculo previo\n");
        }
      }
      else {
        lVar5 = 2;
        pbVar6 = abStack_488;
        pbVar7 = &DAT_00102322;
        do {
          if (lVar5 == 0) break;
          lVar5 = lVar5 + -1;
          bVar9 = *pbVar6 < *pbVar7;
          bVar8 = *pbVar6 == *pbVar7;
          pbVar6 = pbVar6 + (ulong)bVar11 * -2 + 1;
          pbVar7 = pbVar7 + (ulong)bVar11 * -2 + 1;
        } while (bVar8);
        if ((!bVar9 && !bVar8) == bVar9) {
          iVar2 = leer_reporte("data/reporte.txt",auStack_448,0x400);
          if (iVar2 == 0) {
            __printf_chk(1,&DAT_001021b9,auStack_448);
            FUN_001014ce(0,"storage",0,"reporte leido");
          }
          else {
            uVar4 = logs(iVar2);
            __printf_chk(1,"[ERROR] %s\n",uVar4);
            FUN_001014ce(2,"storage",iVar2,"leer reporte");
          }
        }
        else {
          __printf_chk(1,"[ERROR] opcion no valida\n");
        }
      }
    }
    goto LAB_00101c15;
  }
LAB_00101d1f:
  FUN_001014ce(0,&DAT_001021d8,0,&DAT_00102359);
  FUN_001015ac();
LAB_00101d41:
  if (lStack_40 != *(long *)(in_FS_OFFSET + 0x28)) {
                    /* WARNING: Subroutine does not return */
    __stack_chk_fail();
  }
  return uStack_50c;
}


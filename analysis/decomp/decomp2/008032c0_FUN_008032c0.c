// 008032c0 FUN_008032c0 size=127

undefined * FUN_008032c0(undefined *param_1,char *param_2,int param_3)

{
  bool bVar1;
  char cVar2;
  uint uVar3;
  int iVar5;
  int iVar4;
  byte *pbVar6;
  undefined *unaff_EBX;
  byte bVar7;
  
  bVar7 = 0;
  if (((*(short *)(param_1 + 4) == -0x284f) || (bVar1 = FUN_008031c0(param_1), bVar1)) &&
     (unaff_EBX = param_1, 0 < param_3)) {
    pbVar6 = (byte *)(*(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x14));
    iVar5 = *(int *)(param_1 + 0x10) - *(int *)(param_1 + 0xc);
    do {
      while( true ) {
        iVar4 = iVar5 + -1;
        if (iVar5 < 1) {
          *(byte **)(param_1 + 0xc) = pbVar6;
          uVar3 = FUN_008031fc(param_1);
          iVar4 = *(int *)(param_1 + 0x10) - *(int *)(param_1 + 0xc);
          pbVar6 = (byte *)(*(int *)(param_1 + 0xc) + *(int *)(param_1 + 0x14));
          if ((char)(uVar3 >> 8) != '\0') {
            return param_1;
          }
        }
        else {
          uVar3 = (uint)*pbVar6;
          pbVar6 = pbVar6 + 1;
        }
        cVar2 = (char)uVar3;
        if (cVar2 == '\n') goto LAB_00803314;
        iVar5 = iVar4;
        if (cVar2 == '\r') break;
        if ((cVar2 == '\x1a') && ((*(ushort *)(param_1 + 6) & 1) != 0)) goto LAB_00803315;
        *param_2 = cVar2;
        iVar4 = param_3 + -1;
        bVar1 = param_3 < 1;
        param_3 = iVar4;
        param_2 = param_2 + (uint)bVar7 * -2 + 1;
        if (iVar4 == 0 || bVar1) goto LAB_00803315;
      }
    } while (*pbVar6 != 10);
LAB_00803314:
    pbVar6 = pbVar6 + -1;
LAB_00803315:
    *(int *)(param_1 + 0xc) = (int)pbVar6 - *(int *)(param_1 + 0x14);
  }
  return unaff_EBX;
}


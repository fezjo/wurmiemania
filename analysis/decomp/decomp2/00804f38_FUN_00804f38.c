// 00804f38 FUN_00804f38 size=69

int FUN_00804f38(char *param_1,char *param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  char *pcVar4;
  char *pcVar5;
  char *pcVar6;
  bool bVar7;
  
  if (param_1 != (char *)0x0) {
    if (param_2 == (char *)0x0) {
      return 0;
    }
    iVar3 = *(int *)(param_1 + -4) + -1;
    if (-1 < iVar3) {
      iVar1 = *(int *)(param_2 + -4) - iVar3;
      bVar7 = iVar1 == 0;
      pcVar5 = param_2;
      if (!bVar7 && iVar3 <= *(int *)(param_2 + -4)) {
LAB_00804f58:
        do {
          if (iVar1 != 0) {
            iVar1 = iVar1 + -1;
            pcVar4 = pcVar5 + 1;
            bVar7 = *param_1 == *pcVar5;
            pcVar5 = pcVar4;
            if (!bVar7) goto LAB_00804f58;
          }
          if (!bVar7) {
            return 0;
          }
          iVar2 = iVar3;
          pcVar6 = pcVar5;
          pcVar4 = param_1;
          do {
            pcVar4 = pcVar4 + 1;
            if (iVar2 == 0) break;
            iVar2 = iVar2 + -1;
            bVar7 = *pcVar4 == *pcVar6;
            pcVar6 = pcVar6 + 1;
          } while (bVar7);
          if (bVar7) {
            return (int)pcVar5 - (int)param_2;
          }
        } while( true );
      }
    }
  }
  return 0;
}


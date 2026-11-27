// 00804000 FUN_00804000 size=39

undefined4 * FUN_00804000(undefined4 *param_1,undefined4 param_2,char *param_3)

{
  undefined4 uStack_10;
  char *pcStack_c;
  undefined4 uStack_8;
  undefined4 *puStack_4;
  
  if (1 < DAT_008c202c) {
    uStack_10 = 0x804011;
    pcStack_c = param_3;
    uStack_8 = param_2;
    puStack_4 = param_1;
    FUN_00803fe0((int)param_1,param_2,param_3);
    param_1 = &uStack_10;
    (*DAT_008c5014)();
  }
  return param_1;
}


object Form1: TForm1
  Left = 239
  Top = 110
  Width = 577
  Height = 307
  BorderIcons = [biSystemMenu, biMinimize]
  Caption = #1059#1076#1072#1083#1080#1090#1100' '#1089#1090#1088#1086#1082#1080'  FFFFFFFFFFFFFFFFFFFFFFFFFFFFFFFF'
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -19
  Font.Name = 'MS Sans Serif'
  Font.Style = [fsBold]
  OldCreateOrder = False
  OnCreate = FormCreate
  PixelsPerInch = 96
  TextHeight = 24
  object Label1: TLabel
    Left = 16
    Top = 180
    Width = 109
    Height = 24
    Caption = #1057#1084#1077#1097#1077#1085#1080#1077' '
    Visible = False
  end
  object Label2: TLabel
    Left = 16
    Top = 256
    Width = 5
    Height = 16
    Font.Charset = DEFAULT_CHARSET
    Font.Color = clWindowText
    Font.Height = -13
    Font.Name = 'MS Sans Serif'
    Font.Style = [fsBold]
    ParentFont = False
  end
  object Edit1: TEdit
    Left = 120
    Top = 176
    Width = 121
    Height = 32
    TabOrder = 0
    Text = '2800'
    Visible = False
  end
  object Button1: TButton
    Left = 16
    Top = 8
    Width = 541
    Height = 31
    Caption = #1042#1099#1073#1088#1072#1090#1100' '#1080#1089#1093#1086#1076#1085#1099#1081' '#1092#1072#1081#1083
    TabOrder = 1
    OnClick = Button1Click
  end
  object Edit2: TEdit
    Left = 16
    Top = 48
    Width = 545
    Height = 32
    TabOrder = 2
  end
  object Button2: TButton
    Left = 16
    Top = 104
    Width = 542
    Height = 31
    Caption = #1042#1099#1073#1088#1072#1090#1100' '#1082#1086#1085#1077#1095#1085#1099#1081' '#1092#1072#1081#1083
    TabOrder = 3
    OnClick = Button2Click
  end
  object Edit3: TEdit
    Left = 16
    Top = 144
    Width = 545
    Height = 32
    TabOrder = 4
  end
  object Button3: TButton
    Left = 8
    Top = 208
    Width = 553
    Height = 30
    Caption = #1059#1076#1072#1083#1080#1090#1100' FF-'#1089#1090#1088#1086#1082#1080
    TabOrder = 5
    OnClick = Button3Click
  end
  object OpenDialog1: TOpenDialog
    Filter = 'hex|*.hex'
    Left = 531
    Top = 50
  end
  object SaveDialog1: TSaveDialog
    Filter = 'hex|*.hex'
    Left = 533
    Top = 146
  end
end

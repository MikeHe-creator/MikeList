import os, pandas, sys, json, re, string, random,openpyxl

def generate_id() -> str:
    chars = string.ascii_letters + string.digits
    return ''.join(random.choices(chars, k=8))

def getdata(file_path,json_path):
    out_dir = os.path.dirname(json_path)
    xlsx = pandas.ExcelFile(file_path)
    wb = openpyxl.load_workbook(file_path, data_only=False)
    sheets_config = {1: "动漫清单", 2: "影视清单"}
    file_needs_save = False
    for i, prefix in sheets_config.items():
        sheet_name = f"Sheet{i}"
        if sheet_name not in xlsx.sheet_names:
            continue
        df = pandas.read_excel(xlsx, sheet_name=sheet_name)
        ws = wb[sheet_name]
        if "id" not in df.columns:
            file_needs_save = True
            insert_pos = df.columns.get_loc("name") + 1 if "name" in df.columns else 0
            df.insert(insert_pos, "id", "")
            ws.insert_cols(insert_pos + 1)
            ws.cell(row=1, column=insert_pos + 1, value="id")
        id_col_idx = df.columns.get_loc("id") + 1
        for row_idx in range(2, ws.max_row + 1):
            cell = ws.cell(row=row_idx, column=id_col_idx)
            if cell.value is None or str(cell.value).strip() == "":
                new_id = generate_id()
                cell.value = new_id
                df.at[row_idx - 2, "id"] = new_id
                file_needs_save = True
        if "RecordYear" in df.columns:
            df["RecordYear"] = pandas.to_datetime(df["RecordYear"], errors='coerce').dt.strftime("%Y/%m/%d")
        read_value_from_formula(ws, df)
        data_list = df.to_dict(orient="records")
        json_path = os.path.join(out_dir, f"{prefix}.json")
        with open(json_path, "w", encoding="utf-8") as f:
            json.dump(data_list, f, ensure_ascii=False, indent=2)
        print(f"✅ {prefix}.json 导出成功，总计: {len(data_list)} 条数据")
    if file_needs_save:
        wb.save(file_path)

def read_value_from_formula(ws, sheet):
    for col_name in ["illustration", "source"]:
        if col_name in sheet.columns:
            col_idx = None
            for idx, cell in enumerate(ws[1], start=1):
                if cell.value == col_name:
                    col_idx = idx
                    break
            if col_idx is None:
                continue
            new_values = []
            for row_idx in range(2, len(sheet) + 2):
                cell_formula = ws.cell(row=row_idx, column=col_idx).value
                url = extract_hyperlink(cell_formula)
                new_values.append(url)
            sheet[col_name] = new_values

def extract_hyperlink(formula):
    if isinstance(formula, str):
        match = re.search(r'HYPERLINK\("([^"]+)"', formula)
        if match:
            return match.group(1)
    return formula


if __name__ == "__main__":
    file_path = sys.argv[1]
    json_path = sys.argv[2]
    print(f"Python 成功接收到路径: {file_path},{json_path}")
    getdata(file_path,json_path)
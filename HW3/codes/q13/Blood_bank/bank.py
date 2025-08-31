from flask import Flask, request, jsonify

app = Flask(__name__)

# ساختار داده برای ذخیره اطلاعات بانک خون
blood_bank = {
    'A': 3,
    'B': 7,
    'AB': 2,
    'O': 10
}

# حالت بحرانی
critical_mode = False

# 'A', 'B', 'AB', 'O'
first_time = {"A": 0, "B": 0, "AB": 0, "O": 0}

patients = []

# API برای ثبت موجودی اولیه بانک خون
@app.route('/bloodbank/setBank', methods=['POST'])
def set_blood_bank():
    global blood_bank
    data = request.get_json()
    blood_group = data.get('blood_group')
    quantity = data.get('quantity')

    if first_time[blood_group] == 0:
        blood_bank[blood_group] = quantity
        first_time[blood_group] = 1
        print(blood_bank)

        return jsonify({'success': True})
    else:
        return jsonify({'success': False, "Message": "Set total is allowed once at the beginning!"})

# API برای افزودن یا کاهش موجودی بانک خون
@app.route('/bloodbank/addToBank', methods=['PUT'])
def add_to_blood_bank():
    global blood_bank
    global critical_mode
    data = request.get_json()
    blood_group = data.get('blood_group')
    quantity_change = data.get('quantity_change')

    if blood_bank[blood_group] + quantity_change >= 0:
        blood_bank[blood_group] += quantity_change
    else:
        return jsonify({'success': False, 'Message': "Quantity cannot be below 0!"})    
    
    # بررسی وضعیت بحرانی
    critical_mode = check_critical_mode()
    print(blood_bank)
    return jsonify({'success': True, 'critical_mode': critical_mode})

# API برای افزودن بیمار به بانک خون
@app.route('/bloodbank/addPatient', methods=['POST'])
def add_patient():
    global blood_bank
    global critical_mode
    data = request.get_json()
    print(data)
    patient_name = data.get('patient_name')
    blood_group = data.get('blood_group')
    required_quantity = data.get('required_quantity')
    hospital_stay_days = data.get('hospital_stay_days')
    
    maximum_quant = calculate_maximmum_capacity_of_bloodgroup(blood_group)
    print(maximum_quant)

    if (required_quantity * hospital_stay_days <= maximum_quant):
        patients.append({"name": patient_name, "blood_group": blood_group,
                         "quantity_per_day": required_quantity, "stay_days": hospital_stay_days})
        update_after_adding_patient(blood_group, required_quantity * hospital_stay_days)
        print(blood_bank)
        return jsonify({'status': True, "Message": "Patient is registered."})
    else:
        critical_mode = True
        if (required_quantity <= maximum_quant):
            patients.append({"name": patient_name, "blood_group": blood_group,
                         "quantity_per_day": required_quantity, "stay_days": 1})
            update_after_adding_patient(blood_group, required_quantity)
            print(blood_bank)
            return jsonify({'status': True, "Message": "Patient can be treated for only 1 day."})
        else:
            return jsonify({'status': False, "Message": "Not enough blood!"})
   

# API برای چک کردن وضعیت بحرانی
@app.route('/bloodbank/isCriticalModeOn', methods=['GET'])
def is_critical_mode_on():
    global critical_mode
    return jsonify({'critical_mode': critical_mode})

# تابع بررسی وضعیت بحرانی
def check_critical_mode():
    global blood_bank
    global critical_mode
    for patient in patients:
        if (patient["quantity_per_day"] * patient["stay_days"] >
            calculate_maximmum_capacity_of_bloodgroup(patient["blood_group"])):
            critical_mode = True
            return
    critical_mode = False  
    return
    

def update_after_adding_patient(blood_group, total):
    global blood_bank
    if blood_group == 'O':
        Min_ = min(total, blood_bank['O'])
        total -= Min_
        blood_bank['O'] -= Min_
        if total > 0:
            if blood_bank.get('A') > blood_bank.get('B'):
                Min_ = min(total, blood_bank['A'])
                total -= Min_
                blood_bank['A'] -= Min_
                if total > 0:
                    Min_ = min(total, blood_bank['B'])
                    total -= Min_
                    blood_bank['B'] -= Min_
            else:
                Min_ = min(total, blood_bank['B'])
                total -= Min_
                blood_bank['B'] -= Min_
                if total > 0:
                    Min_ = min(total, blood_bank['A'])
                    total -= Min_
                    blood_bank['A'] -= Min_
            if total > 0:
                Min_ = min(total, blood_bank['AB'])
                total -= Min_
                blood_bank['AB'] -= Min_


    if blood_group == 'A':
        Min_ = min(total, blood_bank['A'])
        total -= Min_
        blood_bank['A'] -= Min_
        if total > 0:
            Min_ = min(total, blood_bank['AB'])
            total -= Min_
            blood_bank['AB'] -= Min_
    
    if blood_group == 'B':
        Min_ = min(total, blood_bank['B'])
        total -= Min_
        blood_bank['B'] -= Min_
        if total > 0:
            Min_ = min(total, blood_bank['AB'])
            total -= Min_
            blood_bank['AB'] -= Min_

    if blood_group == 'AB':
        Min_ = min(total, blood_bank['AB'])
        total -= Min_
        blood_bank['AB'] -= Min_

def calculate_maximmum_capacity_of_bloodgroup(blood_group):
    global blood_bank
    if blood_group == 'O':
        return sum(blood_bank.values())
    if blood_group == 'A':
        return (blood_bank.get('A') + blood_bank.get('AB'))
    if blood_group == 'B':
        return (blood_bank.get('B') + blood_bank.get('AB'))
    if blood_group == 'AB':
        return blood_bank.get('AB')

if __name__ == '__main__':
    app.run(debug=True)

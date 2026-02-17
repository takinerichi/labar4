#pragma once

#include <msclr\marshal_cppstd.h>
#include "Airport.h"
#include "StringUtils.h"

using namespace System;
using namespace System::ComponentModel;
using namespace System::Collections;
using namespace System::Windows::Forms;
using namespace System::Data;
using namespace System::Drawing;
using namespace msclr::interop;

namespace AirportSystemWinForms {

    public ref class PassengerInfoForm : public System::Windows::Forms::Form
    {
    public:
        PassengerInfoForm(Airport* airportPtr)
        {
            InitializeComponent();
            airport = airportPtr;
            this->Text = L"\u0418\u043d\u0444\u043e\u0440\u043c\u0430\u0446\u0438\u044f \u043e \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430\u0445";
            this->StartPosition = FormStartPosition::CenterParent;
            LoadStatistics();
            showButton->Visible = true;
            passportTextBox->ReadOnly = false;
        }

        PassengerInfoForm(Airport* airportPtr, String^ passport)
        {
            InitializeComponent();
            airport = airportPtr;
            this->Text = L"\u0411\u0438\u043b\u0435\u0442\u044b \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430";
            this->StartPosition = FormStartPosition::CenterParent;
            this->passportTextBox->Text = passport;
            this->passportTextBox->ReadOnly = true;
            this->showButton->Visible = false;
            ShowPassengerTickets();
            LoadStatistics();
        }

    protected:
        ~PassengerInfoForm()
        {
            if (components)
            {
                delete components;
            }
        }

    private:
        Airport* airport;
        System::Windows::Forms::Label^ passportLabel;
        System::Windows::Forms::TextBox^ passportTextBox;
        System::Windows::Forms::Button^ showButton;
        System::Windows::Forms::DataGridView^ ticketsDataGridView;
        System::Windows::Forms::Label^ totalLabel;
        System::Windows::Forms::Label^ totalValueLabel;
        System::Windows::Forms::GroupBox^ statsGroupBox;
        System::Windows::Forms::Label^ tariffsCountLabel;
        System::Windows::Forms::Label^ tariffsCountValueLabel;
        System::Windows::Forms::Label^ ticketsCountLabel;
        System::Windows::Forms::Label^ ticketsCountValueLabel;
        System::Windows::Forms::Label^ passengersCountLabel;
        System::Windows::Forms::Label^ passengersCountValueLabel;
        System::ComponentModel::Container^ components;

        void InitializeComponent(void)
        {
            this->passportLabel = gcnew System::Windows::Forms::Label();
            this->passportTextBox = gcnew System::Windows::Forms::TextBox();
            this->showButton = gcnew System::Windows::Forms::Button();
            this->ticketsDataGridView = gcnew System::Windows::Forms::DataGridView();
            this->totalLabel = gcnew System::Windows::Forms::Label();
            this->totalValueLabel = gcnew System::Windows::Forms::Label();
            this->statsGroupBox = gcnew System::Windows::Forms::GroupBox();
            this->tariffsCountLabel = gcnew System::Windows::Forms::Label();
            this->tariffsCountValueLabel = gcnew System::Windows::Forms::Label();
            this->ticketsCountLabel = gcnew System::Windows::Forms::Label();
            this->ticketsCountValueLabel = gcnew System::Windows::Forms::Label();
            this->passengersCountLabel = gcnew System::Windows::Forms::Label();
            this->passengersCountValueLabel = gcnew System::Windows::Forms::Label();
            this->statsGroupBox->SuspendLayout();
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ticketsDataGridView))->BeginInit();
            this->SuspendLayout();

            // passportLabel
            this->passportLabel->AutoSize = true;
            this->passportLabel->Location = System::Drawing::Point(20, 20);
            this->passportLabel->Name = L"passportLabel";
            this->passportLabel->Size = System::Drawing::Size(127, 13);
            this->passportLabel->TabIndex = 0;
            this->passportLabel->Text = L"\u041f\u0430\u0441\u043f\u043e\u0440\u0442\u043d\u044b\u0435 \u0434\u0430\u043d\u043d\u044b\u0435:";

            // passportTextBox
            this->passportTextBox->Location = System::Drawing::Point(150, 17);
            this->passportTextBox->Name = L"passportTextBox";
            this->passportTextBox->Size = System::Drawing::Size(150, 20);
            this->passportTextBox->TabIndex = 1;
            this->passportTextBox->MaxLength = 10;

            // showButton
            this->showButton->Location = System::Drawing::Point(310, 15);
            this->showButton->Name = L"showButton";
            this->showButton->Size = System::Drawing::Size(100, 23);
            this->showButton->TabIndex = 2;
            this->showButton->Text = L"\u041f\u043e\u043a\u0430\u0437\u0430\u0442\u044c \u0431\u0438\u043b\u0435\u0442\u044b";
            this->showButton->UseVisualStyleBackColor = true;
            this->showButton->Click += gcnew System::EventHandler(this, &PassengerInfoForm::showButton_Click);

            // ticketsDataGridView
            this->ticketsDataGridView->ColumnHeadersHeightSizeMode = System::Windows::Forms::DataGridViewColumnHeadersHeightSizeMode::AutoSize;
            this->ticketsDataGridView->Location = System::Drawing::Point(20, 50);
            this->ticketsDataGridView->Name = L"ticketsDataGridView";
            this->ticketsDataGridView->Size = System::Drawing::Size(600, 200);
            this->ticketsDataGridView->TabIndex = 3;
            this->ticketsDataGridView->ReadOnly = true;
            this->ticketsDataGridView->AllowUserToAddRows = false;
            this->ticketsDataGridView->AllowUserToDeleteRows = false;
            this->ticketsDataGridView->AutoSizeColumnsMode = DataGridViewAutoSizeColumnsMode::Fill;
            this->ticketsDataGridView->SelectionMode = DataGridViewSelectionMode::FullRowSelect;

            // totalLabel
            this->totalLabel->AutoSize = true;
            this->totalLabel->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
            this->totalLabel->Location = System::Drawing::Point(20, 260);
            this->totalLabel->Name = L"totalLabel";
            this->totalLabel->Size = System::Drawing::Size(141, 17);
            this->totalLabel->TabIndex = 4;
            this->totalLabel->Text = L"\u041e\u0431\u0449\u0430\u044f \u0441\u0442\u043e\u0438\u043c\u043e\u0441\u0442\u044c:";

            // totalValueLabel
            this->totalValueLabel->AutoSize = true;
            this->totalValueLabel->Font = gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold);
            this->totalValueLabel->Location = System::Drawing::Point(170, 260);
            this->totalValueLabel->Name = L"totalValueLabel";
            this->totalValueLabel->Size = System::Drawing::Size(52, 17);
            this->totalValueLabel->TabIndex = 5;
            this->totalValueLabel->Text = L"0.00 \u0440\u0443\u0431.";

            // statsGroupBox
            this->statsGroupBox->Controls->Add(this->tariffsCountLabel);
            this->statsGroupBox->Controls->Add(this->tariffsCountValueLabel);
            this->statsGroupBox->Controls->Add(this->ticketsCountLabel);
            this->statsGroupBox->Controls->Add(this->ticketsCountValueLabel);
            this->statsGroupBox->Controls->Add(this->passengersCountLabel);
            this->statsGroupBox->Controls->Add(this->passengersCountValueLabel);
            this->statsGroupBox->Location = System::Drawing::Point(20, 290);
            this->statsGroupBox->Name = L"statsGroupBox";
            this->statsGroupBox->Size = System::Drawing::Size(600, 100);
            this->statsGroupBox->TabIndex = 6;
            this->statsGroupBox->TabStop = false;
            this->statsGroupBox->Text = L"\u0421\u0442\u0430\u0442\u0438\u0441\u0442\u0438\u043a\u0430 \u0441\u0438\u0441\u0442\u0435\u043c\u044b";

            // tariffsCountLabel
            this->tariffsCountLabel->AutoSize = true;
            this->tariffsCountLabel->Location = System::Drawing::Point(20, 30);
            this->tariffsCountLabel->Name = L"tariffsCountLabel";
            this->tariffsCountLabel->Size = System::Drawing::Size(98, 13);
            this->tariffsCountLabel->TabIndex = 0;
            this->tariffsCountLabel->Text = L"\u041a\u043e\u043b\u0438\u0447\u0435\u0441\u0442\u0432\u043e \u0442\u0430\u0440\u0438\u0444\u043e\u0432:";

            // tariffsCountValueLabel
            this->tariffsCountValueLabel->AutoSize = true;
            this->tariffsCountValueLabel->Location = System::Drawing::Point(150, 30);
            this->tariffsCountValueLabel->Name = L"tariffsCountValueLabel";
            this->tariffsCountValueLabel->Size = System::Drawing::Size(13, 13);
            this->tariffsCountValueLabel->TabIndex = 1;
            this->tariffsCountValueLabel->Text = L"0";

            // ticketsCountLabel
            this->ticketsCountLabel->AutoSize = true;
            this->ticketsCountLabel->Location = System::Drawing::Point(20, 60);
            this->ticketsCountLabel->Name = L"ticketsCountLabel";
            this->ticketsCountLabel->Size = System::Drawing::Size(120, 13);
            this->ticketsCountLabel->TabIndex = 2;
            this->ticketsCountLabel->Text = L"\u041f\u0440\u043e\u0434\u0430\u043d\u043e \u0431\u0438\u043b\u0435\u0442\u043e\u0432:";

            // ticketsCountValueLabel
            this->ticketsCountValueLabel->AutoSize = true;
            this->ticketsCountValueLabel->Location = System::Drawing::Point(150, 60);
            this->ticketsCountValueLabel->Name = L"ticketsCountValueLabel";
            this->ticketsCountValueLabel->Size = System::Drawing::Size(13, 13);
            this->ticketsCountValueLabel->TabIndex = 3;
            this->ticketsCountValueLabel->Text = L"0";

            // passengersCountLabel
            this->passengersCountLabel->AutoSize = true;
            this->passengersCountLabel->Location = System::Drawing::Point(250, 30);
            this->passengersCountLabel->Name = L"passengersCountLabel";
            this->passengersCountLabel->Size = System::Drawing::Size(135, 13);
            this->passengersCountLabel->TabIndex = 4;
            this->passengersCountLabel->Text = L"\u0423\u043d\u0438\u043a\u0430\u043b\u044c\u043d\u044b\u0445 \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u043e\u0432:";

            // passengersCountValueLabel
            this->passengersCountValueLabel->AutoSize = true;
            this->passengersCountValueLabel->Location = System::Drawing::Point(400, 30);
            this->passengersCountValueLabel->Name = L"passengersCountValueLabel";
            this->passengersCountValueLabel->Size = System::Drawing::Size(13, 13);
            this->passengersCountValueLabel->TabIndex = 5;
            this->passengersCountValueLabel->Text = L"0";

            // PassengerInfoForm
            this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
            this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
            this->ClientSize = System::Drawing::Size(640, 410);
            this->Controls->Add(this->statsGroupBox);
            this->Controls->Add(this->totalValueLabel);
            this->Controls->Add(this->totalLabel);
            this->Controls->Add(this->ticketsDataGridView);
            this->Controls->Add(this->showButton);
            this->Controls->Add(this->passportTextBox);
            this->Controls->Add(this->passportLabel);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->MinimizeBox = false;
            this->Name = L"PassengerInfoForm";
            this->Text = L"\u0418\u043d\u0444\u043e\u0440\u043c\u0430\u0446\u0438\u044f \u043e \u043f\u0430\u0441\u0441\u0430\u0436\u0438\u0440\u0430\u0445";
            (cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->ticketsDataGridView))->EndInit();
            this->statsGroupBox->ResumeLayout(false);
            this->statsGroupBox->PerformLayout();
            this->ResumeLayout(false);
            this->PerformLayout();
        }

        void LoadStatistics()
        {
            tariffsCountValueLabel->Text = airport->getTariffsCount().ToString();
            ticketsCountValueLabel->Text = airport->getTicketsCount().ToString();
            passengersCountValueLabel->Text = airport->getUniquePassengersCount().ToString();
        }

        void ShowPassengerTickets()
        {
            ticketsDataGridView->Columns->Clear();
            ticketsDataGridView->Columns->Add("Destination", L"\u041d\u0430\u043f\u0440\u0430\u0432\u043b\u0435\u043d\u0438\u0435");
            ticketsDataGridView->Columns->Add("Class", L"\u041a\u043b\u0430\u0441\u0441");
            ticketsDataGridView->Columns->Add("Price", L"\u0426\u0435\u043d\u0430 (\u0440\u0443\u0431.)");
            ticketsDataGridView->Rows->Clear();

            std::string passport = marshal_as<std::string>(passportTextBox->Text);

            if (!isValidPassport(passport))
            {
                MessageBox::Show(L"\u041f\u0430\u0441\u043f\u043e\u0440\u0442\u043d\u044b\u0435 \u0434\u0430\u043d\u043d\u044b\u0435 \u0434\u043e\u043b\u0436\u043d\u044b \u0441\u043e\u0434\u0435\u0440\u0436\u0430\u0442\u044c \u0440\u043e\u0432\u043d\u043e 10 \u0446\u0438\u0444\u0440!",
                    L"\u041e\u0448\u0438\u0431\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }

            double total = 0.0;
            auto tickets = airport->getTickets();

            for (size_t i = 0; i < tickets.size(); i++)
            {
                Ticket* ticket = tickets[i];

                if (ticket->passportData == passport)
                {
                    String^ dest = marshal_as<String^>(ticket->tariff->destination);
                    String^ sClass = Utf8ToManagedString(serviceClassToString(ticket->tariff->serviceClass));
                    String^ price = ticket->getPrice().ToString("F2");

                    ticketsDataGridView->Rows->Add(dest, sClass, price);
                    total += ticket->getPrice();
                }
            }

            totalValueLabel->Text = String::Format(L"{0:F2} \u0440\u0443\u0431.", total);
        }

        void showButton_Click(System::Object^ sender, System::EventArgs^ e)
        {
            ShowPassengerTickets();
        }
    };
}
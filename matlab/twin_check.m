% twin_check.m - Check C4: an independent twin of the C program (Role D)
% Group 9: Heat Pump or Boiler? A Running-Cost Calculator for a Derry Home
%
% MATLAB works out the whole year again from the temperatures and the inputs,
% written from the equations (not copied from the C code), and compares 18
% numbers with the ones the C program wrote. A mistake in one program is very
% unlikely to be repeated in the other, so agreement is good evidence.
% Reads: ../results/inputs.dat, ../results/hourly.dat, ../results/annual.dat

clear

inp = load('../results/inputs.dat');     % H T_bal eta p_elec p_gas p_oil kWh_per_litre
h   = load('../results/hourly.dat');     % month day hour T q e35 e55
a   = load('../results/annual.dat');     % the C program's 18 headline numbers

H = inp(1);  Tbal = inp(2);  eta = inp(3);
p_elec = inp(4);  p_gas = inp(5);  p_oil = inp(6);  kwh_l = inp(7);
T = h(:,4);                              % outdoor temperature, every hour
n = length(T);

% 1. heat demand, without a loop: (T < Tbal) is 1 in cold hours, 0 in warm ones
dh = (Tbal - T) .* (T < Tbal);           % degree-hours in each hour
UA = H / sum(dh);                        % kW/K
q  = UA * dh;                            % heat in each hour, kWh

% 2. COP from the datasheet points (typed here from Table I)
cop = zeros(n, 1);
for i = 1:n
    if T(i) <= -7
        cop(i) = 3.32;
    elseif T(i) <= 2
        cop(i) = 3.32 + (T(i) + 7) / 9 * (4.12 - 3.32);
    elseif T(i) < 7
        cop(i) = 4.12 + (T(i) - 2) / 5 * (4.99 - 4.12);
    else
        cop(i) = 4.99;
    end
end
e35 = q ./ cop;                          % electricity, 35 C flow
e55 = q ./ (0.82 * cop);                 % electricity, 55 C flow (radiators)

% 3. the year's totals, costs (GBP) and break-even prices (p/kWh)
spf35  = sum(q) / sum(e35);
spf55  = sum(q) / sum(e55);
fuel   = H / eta;                        % boiler fuel, kWh
litres = fuel / kwh_l;
oil_kwh = p_oil / kwh_l;                 % oil price per kWh
twin = [sum(q), UA, sum(dh) / 24, max(q), spf35, spf55, sum(e35), sum(e55), ...
        fuel, litres, litres * p_oil / 100, fuel * p_gas / 100, ...
        sum(e35) * p_elec / 100, sum(e55) * p_elec / 100, ...
        oil_kwh * spf35 / eta, p_gas * spf35 / eta, ...
        oil_kwh * spf55 / eta, p_gas * spf55 / eta];

% 4. compare with the C program
names = char('heat (kWh)', 'UA (kW/K)', 'degree days', 'peak (kW)', 'SPF 35 C', ...
             'SPF 55 C', 'elec 35 C (kWh)', 'elec 55 C (kWh)', 'fuel (kWh)', ...
             'oil (litres)', 'oil cost (GBP)', 'gas cost (GBP)', 'HP 35 cost (GBP)', ...
             'HP 55 cost (GBP)', 'BE oil 35 (p)', 'BE gas 35 (p)', 'BE oil 55 (p)', ...
             'BE gas 55 (p)');
rel = abs(twin - a) ./ abs(a);           % relative difference of each number

fprintf('\n  CHECK C4: independent twin in MATLAB\n')
fprintf('  %-18s %14s %14s %10s\n', 'Quantity', 'C program', 'MATLAB', 'Rel. diff')
for k = 1:length(a)
    fprintf('  %-18s %14.4f %14.4f %10.1e\n', names(k,:), a(k), twin(k), rel(k))
end
fprintf('  Largest hourly difference: heat %.1e kWh, electricity %.1e kWh\n', ...
        max(abs(q - h(:,5))), max(abs(e35 - h(:,6))))

if max(rel) < 0.001
    fprintf('  C4 PASS: all %d numbers agree to within 0.1%% (largest %.1e)\n\n', ...
            length(a), max(rel))
else
    fprintf('  C4 FAIL: largest relative difference %.1e\n\n', max(rel))
end

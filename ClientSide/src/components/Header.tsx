import React from 'react';
import { Info } from 'lucide-react';

const Header: React.FC = () => {
  return (
    <header className="w-full bg-gradient-to-l from-blue-600 to-blue-700 text-white p-6 shadow-md">
      <div className="max-w-4xl mx-auto">
        <h1 className="text-3xl font-bold text-center mb-2">שליטה על הרובוט</h1>
        <div className="flex items-center justify-center text-center text-sm bg-blue-800 bg-opacity-20 rounded-lg p-3 mt-2">
          <Info size={18} className="ml-2 flex-shrink-0" />
          <p>ודא שהרובוט מחובר לחשמל ושהמכשיר שלך מחובר לאינטרנט</p>
        </div>
      </div>
    </header>
  );
};

export default Header;
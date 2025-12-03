import React from 'react';
import { Power, PowerOff } from 'lucide-react';
import { useRobot } from '../context/RobotContext';

const ControlPanel: React.FC = () => {
  const { isRobotOn, isLoading, error, turnOn, turnOff } = useRobot();

  return (
    <div className="w-full max-w-md bg-white rounded-xl shadow-lg p-6 md:p-8 transition-all duration-300 transform hover:shadow-xl">
      <div className="flex flex-col gap-6">
        {/* Status Indicator */}
        <div className="text-center mb-2">
          <div
            className={`inline-flex items-center justify-center px-4 py-2 rounded-full text-sm font-medium transition-colors duration-300 ${
              isRobotOn
                ? 'bg-green-100 text-green-800'
                : 'bg-red-100 text-red-800'
            }`}
          >
            <span
              className={`h-3 w-3 rounded-full mr-2 ${
                isRobotOn ? 'bg-green-500' : 'bg-red-500'
              }`}
            ></span>
            {isRobotOn ? 'רובוט פעיל' : 'רובוט כבוי'}
          </div>
        </div>

        {/* Control Buttons */}
        <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
          <button
            onClick={turnOn}
            disabled={isRobotOn || isLoading}
            className={`flex items-center justify-center gap-2 py-4 px-6 rounded-lg text-white font-medium transition-all duration-300 ${
              isRobotOn
                ? 'bg-gray-400 cursor-not-allowed opacity-60'
                : 'bg-green-500 hover:bg-green-600 shadow-md hover:shadow-lg active:transform active:scale-95'
            }`}
          >
            <Power size={24} />
            <span>הפעל רובוט</span>
          </button>
          
          <button
            onClick={turnOff}
            disabled={!isRobotOn || isLoading}
            className={`flex items-center justify-center gap-2 py-4 px-6 rounded-lg text-white font-medium transition-all duration-300 ${
              !isRobotOn
                ? 'bg-gray-400 cursor-not-allowed opacity-60'
                : 'bg-red-500 hover:bg-red-600 shadow-md hover:shadow-lg active:transform active:scale-95'
            }`}
          >
            <PowerOff size={24} />
            <span>כבה רובוט</span>
          </button>
        </div>

        {/* Error Message */}
        {error && (
          <div className="text-center mt-4 p-3 bg-red-100 text-red-700 rounded-lg animate-fade-in">
            {error}
          </div>
        )}

        {/* Loading State */}
        {isLoading && (
          <div className="text-center mt-4">
            <div className="inline-flex items-center px-4 py-2 font-semibold leading-6 text-sm rounded-md text-gray-700">
              <svg
                className="animate-spin -ml-1 mr-3 h-5 w-5 text-blue-600"
                xmlns="http://www.w3.org/2000/svg"
                fill="none"
                viewBox="0 0 24 24"
              >
                <circle
                  className="opacity-25"
                  cx="12"
                  cy="12"
                  r="10"
                  stroke="currentColor"
                  strokeWidth="4"
                ></circle>
                <path
                  className="opacity-75"
                  fill="currentColor"
                  d="M4 12a8 8 0 018-8V0C5.373 0 0 5.373 0 12h4zm2 5.291A7.962 7.962 0 014 12H0c0 3.042 1.135 5.824 3 7.938l3-2.647z"
                ></path>
              </svg>
              מתחבר...
            </div>
          </div>
        )}
      </div>
    </div>
  );
};

export default ControlPanel;